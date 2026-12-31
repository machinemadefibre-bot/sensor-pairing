// From Android/, build the separate stages first. No decoded contents leave this process.
const fs=require('node:fs'), assert=require('node:assert/strict'), crypto=require('node:crypto')
const {execFileSync}=require('node:child_process')
const out='out/simd/',names=process.argv.slice(2)
const sha=b=>crypto.createHash('sha256').update(b).digest('hex')
const median=values=>[...values].sort((a,b)=>a-b)[values.length>>1]
const units=names.map(name=>{
  const bytes=fs.readFileSync(out+name+'.wasm')
  const e=new WebAssembly.Instance(new WebAssembly.Module(bytes),{
    wasi_snapshot_preview1:{random_get:(p,n)=>{crypto.randomFillSync(new Uint8Array(e.memory.buffer,p,n));return 0}}
  }).exports
  e._initialize()
  return {name,e,sha256:sha(bytes),get:(p,n)=>Buffer.from(e.memory.buffer,p,n)}
})
assert.equal(units[0].name,'original')
const report={cpu:require('node:os').cpus()[0].model,node:process.version,v8:process.versions.v8,
  modules:Object.fromEntries(units.map(u=>[u.name,u.sha256])),checks:0,bytesPerVariant:0,stages:{}}
function measure(name,n,call,pointer,count=0) {
  const results=units.map(u=>{
    call(u.e)
    return u.get(pointer(u.e),n)
  })
  for(let i=1;i<units.length;i++)assert.ok(results[0].equals(results[i]),units[i].name+' '+name+' '+n)
  report.checks++; report.bytesPerVariant+=n
  if(!count)return
  const stats={n,count,raw:{},median_ms:{}}
  for(const u of units)stats.raw[u.name]=[]
  for(let pass=-2;pass<9;pass++)for(let k=0;k<units.length;k++){
    const u=units[(k+pass+2)%units.length]
    let t=performance.now()
    for(let i=0;i<count;i++)call(u.e)
    t=(performance.now()-t)/count
    if(pass>=0)stats.raw[u.name].push(+t.toFixed(6))
  }
  for(const u of units){
    assert.ok(results[0].equals(u.get(pointer(u.e),n)))
    stats.median_ms[u.name]=median(stats.raw[u.name])
  }
  report.stages[name]=stats
  console.error(name,stats.median_ms)
}
// The original has no zero-bias pass. Use summed rectangles as its oracle.
function checkUnbiased(w,h,src){
  const stride=w+1,sums=new Uint32Array(stride*(h+1)),expected=Buffer.alloc(w*h)
  for(let y=0;y<h;y++)for(let x=0;x<w;x++){
    const i=y*stride+x
    sums[i+stride+1]=src[y*w+x]+sums[i+1]+sums[i+stride]-sums[i]
  }
  for(let y=0;y<h;y++)for(let x=0;x<w;x++){
    const l=Math.max(0,x-20),r=Math.min(w,x+21),t=Math.max(0,y-20),b=Math.min(h,y+21)
    const s=sums[b*stride+r]+sums[t*stride+l]-sums[t*stride+r]-sums[b*stride+l]
    expected[y*w+x]=src[y*w+x]<s/((b-t)*(r-l))?0:255
  }
  for(const u of units.slice(1)){
    u.e.testVector_filter_image(20,5)
    assert.ok(expected.equals(u.get(u.image,w*h)),u.name+' unbiased')
  }
  report.unbiasedChecks=(report.unbiasedChecks||0)+1
  report.unbiasedBytes=(report.unbiasedBytes||0)+w*h
}
function run(width,height,rgba,w,h,tag='') {
  const n=w*h, rows=Math.min(height,128)
  for(const u of units){
    assert.equal(u.e.vision_wrk_append_photoRow(1),0)
    const p=u.e.vision_wrk_prepare_photoStripe_bor_px(width,height)
    assert.ok(p)
    assert.equal(u.e.vision_wrk_append_photoRow(rows+1),0)
    u.get(p,width*rows*4).set(rgba.subarray(0,width*rows*4))
  }
  measure(tag+'gray',rows*width,e=>{e.testVector_reset_rowCount();e.vision_wrk_append_photoRow(rows)},e=>e.testVector_get_grayscaleImage_bor_px(),tag?12:0)
  for(const u of units){
    const e=u.e
    const stripe=e.vision_wrk_prepare_photoStripe_bor_px(width,height)
    for(let y=0;y<height;y+=128){
      let r=Math.min(height-y,128)
      u.get(stripe,r*width*4).set(rgba.subarray(y*width*4,(y+r)*width*4))
      assert.equal(e.vision_wrk_append_photoRow(r),1)
    }
    u.image=e.testVector_prepare_imageBuffer_bor_px(w,h)
    assert.ok(u.image)
    u.work=e.testVector_get_workBuffer_bor_px()
  }
  const target=e=>units.find(u=>u.e===e).image
  const work=e=>e.testVector_get_workBuffer_bor_px()
  measure(tag+'gray_full',width*height,()=>{},e=>e.testVector_get_grayscaleImage_bor_px())
  measure(tag+'copy',n,e=>e.testVector_extract_region(0,0,1),target)
  measure(tag+'extract',n,e=>e.testVector_extract_region(0,0,Math.min(width/w,height/h)*1.0001),target,tag?1:0)
  const map=m=>{for(const {e} of units)new Float64Array(e.memory.buffer,e.testVector_get_projectionMatrix_bor(),9).set(m)}
  map([1.13,0.033,2,-0.08,1.06,4,0.000009,0.00004,1])
  measure(tag+'rectify',n,e=>e.testVector_rectify_image(width*0.5,height*0.5,1.75),target,tag?1:0)
  measure(tag+'smooth',n,e=>e.testVector_smooth_image(),work,tag?5:0)
  const modes=tag?[[12,1],[7,4]]:[[0,4],[5,4],[7,4],[8,3],[12,1],[20,1]]
  for(const [r,k] of modes)measure(tag+(k===4?'sharp':'local')+r,n,e=>e.testVector_filter_image(r,k),target,tag?2:0)
  if(!tag){
    checkUnbiased(w,h,units[0].get(work(units[0].e),n))
    map([1,0,0,0,1,0,0,0,1])
    measure('boundary',n,e=>e.testVector_rectify_image(w*0.5-1,h*0.5,1),target)
    measure('top',n,e=>e.testVector_rectify_image(w*0.5-1,h*0.5-1,1),target)
    map([1,0,0,0,1,0,1,0,1-w])
    measure('zeroZ',n,e=>e.testVector_rectify_image(w*0.5,h*0.5,1),target)
    measure('nan',n,e=>e.testVector_rectify_image(NaN,h*0.5,1),target)
  }
  for(const u of units)u.e.vision_wrk_release_photo()
}
let state=3407
for(const [w,h] of [[2,2],[17,7],[31,33],[67,49],[4096,31],[49,4096]]){
  const rgba=Buffer.alloc(w*h*4)
  for(let i=0;i<rgba.length;i++){state=(Math.imul(state,1664525)+1013904223)>>>0;rgba[i]=state>>>24}
  run(w,h,rgba,w,h)
}
if(names.includes('coverage')){
  const e=units.find(u=>u.name==='coverage').e
  const edges=JSON.parse(fs.readFileSync(out+'edges.json'))
  const counts=new Uint32Array(e.memory.buffer,e.testVector_get_branchCount_bor_elem(),edges.length*2)
  report.conditions=edges.map((edge,i)=>[edge,counts[i*2],counts[i*2+1]])
  report.taken=counts.reduce((acc,n)=>acc+(n>0),0); report.total=counts.length
  console.error(report.taken,report.total,report.conditions.filter(row=>!row[1]||!row[2]))
}else{
  for(const [tag,path] of [['plate/','../交付/制码工具/样张/12B.png'],['field/','../test-inputs/现场诊断/input.jpg']]){
    if(tag==='field/'&&!fs.existsSync(path))continue
    const b=execFileSync('python',['-B','-c', 'import struct,sys;sys.path.insert(0,".tools/testlib");from PIL import Image,ImageOps;im=ImageOps.exif_transpose(Image.open(sys.argv[1])).convert("RGBA");sys.stdout.buffer.write(struct.pack("<II",*im.size)+im.tobytes())',path],{maxBuffer:128*1024*1024})
    run(b.readUInt32LE(),b.readUInt32LE(4),b.subarray(8),1281,809,tag)
  }
}
console.log(JSON.stringify(report,null,2))
