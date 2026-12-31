// Byte-identical modules from the signed APKs. Only aggregate metrics are written.
const fs=require('node:fs'),os=require('node:os'),crypto=require('node:crypto'),assert=require('node:assert/strict')
const sharp=require('sharp'),zip=require('jszip')
const {sample,digest,expected}=require('./scenes.cjs')
const layout=require('../uni-x/src/domain/defaults.json').t_mold_spec[0]
const [from,to,localImage,prebits]=process.argv.slice(2)
const slots=Object.values(layout.slot_roi_json)
const stamp=n=>+n.toFixed(2)
function build(name,bytes){
  assert(WebAssembly.validate(bytes))
  const module=new WebAssembly.Module(bytes)
  const abi=[WebAssembly.Module.imports(module),WebAssembly.Module.exports(module)]
  return {name,sha256:digest(bytes),bytes:bytes.length,abi:digest(JSON.stringify(abi)),module,times:{}}
}
function one(unit,{data,info:{width,height,channels}}){
  assert.equal(channels,4)
  const c=new WebAssembly.Instance(unit.module,{wasi_snapshot_preview1:{random_get(p,n){
    crypto.randomFillSync(new Uint8Array(c.memory.buffer,p,n));return 0
  }}}).exports
  c._initialize()
  Object.values(layout.corner_tags_json).forEach(({tag,x,y},i)=>{
    Buffer.from(c.memory.buffer).write(tag+'\0',c.pairing_get_inputBuffer_bor_byte())
    assert(c.tray_wrk_set_marker(i,x,y))
  })
  const start=performance.now()
  const p=c.vision_wrk_prepare_photoStripe_bor_px(width,height)
  assert(p)
  for(let y=0;y<height;y+=128){
    const n=Math.min(128,height-y)
    new Uint8Array(c.memory.buffer,p,n*width*4).set(data.subarray(y*width*4,(y+n)*width*4))
    assert(c.vision_wrk_append_photoRow(n))
  }
  const pixels=performance.now()
  const focus=c.vision_wrk_calculate_focusScore(),rc=c.vision_wrk_locate_marker(),mask=c.vision_wrk_get_cornerMask_bit(),issue=c.vision_wrk_get_cornerIssue()
  const located=performance.now()
  const batch=rc!==1?[]:slots.map(({x,y,width:w,height:h},i)=>{
    const ptr=c.vision_wrk_read_slot_bor_byte(i,x,y,w,h),mem=Buffer.from(c.memory.buffer)
    assert(ptr)
    return {raw:mem.toString('utf8',ptr,mem.indexOf(0,ptr)),multi:c.vision_wrk_get_ambiguityStatus()}
  })
  c.vision_wrk_release_photo()
  const end=performance.now()
  const answer={rc,mask,issue,focus,batch}
  const summary={rc,mask,issue,focus,hits:batch.filter(p=>p.raw).length,multiple:batch.filter(p=>p.multi).length,
    wrong:batch.filter((p,i)=>p.raw&&p.raw!==expected[i]).length,bytes:c.memory.buffer.byteLength}
  return {answer,summary,ms:{total:stamp(end-start),rgba:stamp(pixels-start),locate:stamp(located-pixels),slots:stamp(end-located)}}
}
async function main(){
  const source=fs.readFileSync(from),candidate=fs.readFileSync(to)
  const old=await zip.loadAsync(source),now=await zip.loadAsync(candidate)
  const core=(bag,file='pair.wasm')=>bag.file('assets/'+file).async('nodebuffer')
  const units=[build('baseline',await core(old)),build('scalar',await core(now)),build('simd',await core(now,'pair-simd.wasm'))]
  if(prebits)units.push(build('prebits',fs.readFileSync(prebits)))
  assert.equal(new Set(units.map(u=>u.abi)).size,1)
  const report={node:process.version,v8:process.versions.v8,cpu:os.cpus()[0].model,baseline:digest(source),candidate:digest(candidate),
    inputs:{},warmup:'one base run per module',rounds:units.length,units}
  const scenes=['base','gradient','glare','tilt','collision','noise']
  if(localImage)scenes.push('capture')
  for(const name of scenes){
    let image
    if(name==='noise'){
      const data=Buffer.alloc(3000*4000*4)
      let n=1
      for(let i=0;i<data.length;i+=4){
        n=(Math.imul(n,1664525)+1013904223)>>>0
        data[i]=data[i+1]=data[i+2]=n>>>24
        data[i+3]=255
      }
      image={data,info:{width:3000,height:4000,channels:4}}
      report.inputs[name]=digest(data)
    }else{
      const bytes=name==='capture'?fs.readFileSync(localImage):sample(name)
      report.inputs[name]=digest(bytes).slice(0,name==='capture'?8:64)
      image=await sharp(bytes).autoOrient().ensureAlpha().raw().toBuffer({resolveWithObject:true})
    }
    if(name==='base')for(const u of units)one(u,image)
    const reference={}
    for(let r=0;r<report.rounds;r++)for(let j=0;j<units.length;j++){
      const unit=units[(r+j)%units.length]
      const {answer,summary,ms}=one(unit,image)
      const k=unit.name==='baseline'?'old':'new'
      reference[k]??=answer
      // Compare raw results in memory, never include payloads in assertion output.
      assert(JSON.stringify(reference[k])===JSON.stringify(answer),name+' '+unit.name+' result mismatch')
      const rec=unit.times[name]??={...summary,runs:[]}
      rec.runs.push(ms)
    }
    for(const unit of units){
      const rec=unit.times[name]
      rec.median=Object.fromEntries(Object.keys(rec.runs[0]).map(key=>{
        const t=rec.runs.map(r=>r[key]).sort((a,b)=>a-b)
        return [key,stamp((t[Math.floor(t.length/2)]+t[Math.floor((t.length-1)/2)])/2)]
      }))
    }
    console.error(name,units.map(u=>[u.name,u.times[name].median.total,u.times[name].hits,u.times[name].wrong]))
  }
  for(const u of units)delete u.module
  console.log(JSON.stringify(report,null,2))
}
main().catch(e=>{console.error(e.name,e.message);process.exitCode=1})
