const fs=require("fs"),assert=require("assert").strict;
const file=process.argv[2];
const m=new WebAssembly.Module(fs.readFileSync(file));
console.log("WASM",file)
const e=new WebAssembly.Instance(m,{wasi_snapshot_preview1:{random_get(p,n){require("crypto").randomFillSync(new Uint8Array(e.memory.buffer,p,n));return 0;}}}).exports;
e._initialize();
const read=p=>{let buf=Buffer.from(e.memory.buffer);return buf.toString("utf8",p,buf.indexOf(0,p));};
const seed=JSON.parse(fs.readFileSync("uni-x/src/domain/defaults.json","utf8"));
const spec=seed.t_mold_spec[0],plan=seed.t_point_template.find(p=>p.template_id==="12B")
function applyLayout(){
  Object.values(spec.corner_tags_json).forEach(({tag,x,y},i)=>{
    Buffer.from(e.memory.buffer).write(tag+"\0",e.pairing_get_inputBuffer_bor_byte())
    assert(e.tray_wrk_set_marker(i,x,y))
  })
}
applyLayout()
const expect=JSON.parse(fs.readFileSync("out/expect.json"));
for(const f of process.argv.slice(3)){
  const name=require("path").basename(f,".gray"),im=fs.readFileSync(f),w=im.readUInt32LE(0),h=im.readUInt32LE(4);
  const p=e.vision_wrk_prepare_photoStripe_bor_px(w,h);assert(p);const buf=new Uint8Array(e.memory.buffer,p,w*128*4);
  const start=performance.now();
  for(let y=0;y<h;y+=128){
    let n=Math.min(h-y,128);
    for(let j=0;j<w*n;j++)buf[j*4]=buf[j*4+1]=buf[j*4+2]=im[8+y*w+j];
    assert(e.vision_wrk_append_photoRow(n));
  }
  if(name==="tagonly")assert.equal(read(e.vision_wrk_read_singleCode_bor_byte()),"");
  else if(["one","wide-one"].includes(name))assert.equal(read(e.vision_wrk_read_singleCode_bor_byte()),expect[0]);
  else if(name==="url")assert.equal(read(e.vision_wrk_read_singleCode_bor_byte()),"https://a/?sn=ABCDEF2600123456789&type=S1");
  else if(["two","near-two","low-one","normal-one"].includes(name)){assert.equal(read(e.vision_wrk_read_singleCode_bor_byte()),"");assert(e.vision_wrk_get_ambiguityStatus());}
  else if(["bad","blank","mirror"].includes(name))assert(e.vision_wrk_locate_marker()<0);
  else{
    assert.equal(e.vision_wrk_locate_marker(),1,name);
    assert.equal(e.vision_wrk_get_cornerMask_bit(),name==="clipped"?14:15,name);
    e.pairing_reset_deviceList();
    Object.values(plan.slot_mapping_json).forEach(({device_type},i)=>assert(e.pairing_set_targetType(i+1,Number(device_type.slice(1)))));
    for(let i=1;i<=12;i++) {
      let {x,y,width,height}=Object.values(spec.slot_roi_json)[i-1];
      let value=read(e.vision_wrk_read_slot_bor_byte(i,x,y,width,height));
      if((name==="double" && i<2)||(name==="low" && i===1)){
         assert.equal(value,"");assert(e.vision_wrk_get_ambiguityStatus());
         e.pairing_mark_multipleCode(i);assert.equal(e.pairing_get_slotStatus(i),7);continue;
      }
      assert.equal(value,(name==="gap"&&i===5)?"":expect[i-1],name+" "+i+" "+value);
      Buffer.from(e.memory.buffer).write(value+"\0",e.pairing_get_inputBuffer_bor_byte());e.pairing_assign_device(i,0,-1);
    }
    assert.equal(e.pairing_get_pairedDeviceCount_elem(),["gap","double","low"].includes(name)?0:12);
  }
  console.log(name,Math.round(performance.now()-start)+" ms",e.memory.buffer.byteLength);
  e.vision_wrk_release_photo();
}

