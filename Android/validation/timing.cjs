const fs=require('fs'), path=require('path'), assert=require('assert').strict, crypto=require('crypto')
const seed=JSON.parse(fs.readFileSync('uni-x/src/domain/defaults.json','utf8'))
const expected=JSON.parse(fs.readFileSync('out/expect.json','utf8'))
const defaults=seed.t_mold_spec[0]
const names=['base','oblique','oblique2']
const candidates=process.argv.slice(2)
const clock=()=>performance.now()
const files=names.map(name=>{
 const image=fs.readFileSync(path.join('out',name+'.gray')),w=image.readUInt32LE(0),h=image.readUInt32LE(4)
 const rgba=Buffer.alloc(w*h*4)
 for(let j=0;j<w*h;j++)rgba[4*j]=rgba[4*j+1]=rgba[4*j+2]=image[8+j]
 return {name,w,h,rgba}
})
function open(file) {
 const bytes=fs.readFileSync(file)
 const t=clock()
 const module=new WebAssembly.Module(bytes)
 const e=new WebAssembly.Instance(module,{wasi_snapshot_preview1:{random_get:(p,n)=>{crypto.randomFillSync(new Uint8Array(e.memory.buffer,p,n));return 0}}}).exports
 e._initialize()
 const ms=clock()-t
 const put=text=>Buffer.from(e.memory.buffer).write(text+'\0',e.pairing_get_inputBuffer_bor_byte())
 if(e.tray_wrk_set_marker)Object.values(defaults.corner_tags_json).forEach(({x,y,tag},i)=>{
   put(tag);assert(e.tray_wrk_set_marker(i,x,y))
 })
 function test({w,h,rgba}){
   const t=clock()
   const p=e.vision_wrk_prepare_photoStripe_bor_px(w,h);assert(p)
   const buf=new Uint8Array(e.memory.buffer,p,w*128*4)
   for(let y=0;y<h;y+=128){
     const n=Math.min(128,h-y)
     buf.set(rgba.subarray(y*w*4,(y+n)*w*4))
     assert(e.vision_wrk_append_photoRow(n))
   }
   const pixels=clock()
   assert(e.vision_wrk_calculate_focusScore()>0)
   assert.equal(e.vision_wrk_locate_marker(),1)
   const locate=clock()
   e.pairing_reset_deviceList(5)
   Object.values(defaults.slot_roi_json).forEach(({x,y,width,height},i)=>{
     if(e.tray_wrk_set_marker&&i)assert(e.pairing_set_targetType(i,i<7?1:i<10?2:3))
     const start=e.vision_wrk_read_slot_bor_byte(i,x,y,width,height)
     const memory=Buffer.from(e.memory.buffer)
     const code=memory.toString('utf8',start,memory.indexOf(0,start))
     assert.equal(code,expected[i]);put(code);e.pairing_assign_device(i,0,-1)
   })
   assert.equal(e.pairing_get_pairedDeviceCount_elem(),12)
   e.vision_wrk_release_photo()
   const end=clock()
   return [+((end-t).toFixed(2)),+(pixels-t).toFixed(2),+(locate-pixels).toFixed(2),+(end-locate).toFixed(2),e.memory.buffer.byteLength]
 }
 return {file,sha256:crypto.createHash('sha256').update(bytes).digest('hex'),ms,test,times:{}}
}
const units=candidates.map(open)
for(let idx=0;idx<files.length;idx++){
 const f=files[idx]
 for(const unit of units)unit.times[f.name]=[]
 for(let run=0;run<7;run++){
   for(let j=0;j<units.length;j++){
     const unit=units[(j+run+idx)%units.length]
     unit.times[f.name].push(unit.test(f))
   }
 }
}
for(const unit of units) {
 unit.medians={}
 for(const [key,times] of Object.entries(unit.times)){
    unit.medians[key]=times[0].map((_,i)=>{
       const vals=times.slice(1).map(x=>x[i]).sort((a,b)=>a-b)
       return +((vals[2]+vals[3])/2).toFixed(2)
    })
 }
}
console.log(JSON.stringify({node:process.version,v8:process.versions.v8,cpu:require('os').cpus()[0].model,fields:["total_ms","copy_ms","locate_ms","read_ms","linear_bytes"],units},null,2))
