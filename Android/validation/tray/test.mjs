import {bindPairing} from '../../uni-x/src/domain/pairing.js'
import fs from 'node:fs'
import assert from 'node:assert/strict'
import {createReader} from '../../uni-x/src/domain/scan.js'
import {cabinetFromCode} from '../../uni-x/src/domain/catalog.js'
import {readCabinet} from '../../uni-x/src/contracts/catalog.js'
const spec=JSON.parse(fs.readFileSync('uni-x/src/domain/defaults.json')).t_mold_spec[0]
const mold={corners:Object.values(spec.corner_tags_json),roi:Object.values(spec.slot_roi_json)}
const targets=mold.roi.map((_,i)=>({i,j:i}))
const engine=createReader(new WebAssembly.Module(fs.readFileSync(process.argv[2])))
bindPairing(engine.C)
const failures=[]
let baseline
for(const file of ['full',...fs.readdirSync('out/tray').map(s=>s.slice(0,-5)).filter(s=>s!=='full')]){
 const im=fs.readFileSync('out/tray/'+file+'.gray')
 const single=/single/i.test(file), stress=file.startsWith('stress'), v2=stress||file.startsWith('long')
 const payload=stress?'附加:\x1dabc'.repeat(14):'factory=East;room=01;serial=20261216-00000001'
 const cabinet=stress?'柜A':'AH01'
 const body=v2?'4:'+cabinet+payload:cabinet
 const dir=[{project:'P',room:'R',cabinet}]
 const start=performance.now()
 const r=await engine.scanLive(im.subarray(8),im.readUInt32LE(0),im.readUInt32LE(4),mold,single?null:targets)
 const raw=r.batch?.map(b=>b.raw)
 if(file==='full') baseline=raw
 console.log(file,r.rc,r.issue,r.mask,r.cabinetVersion,r.corners?.length,raw?.filter(Boolean).length,Math.round(performance.now()-start),engine.C.memory.buffer.byteLength)
 try{
 if(single||v2||/^(full|miss|warp)/.test(file)){
   if(single) assert.equal(r.raw,(v2?'V2':'V1')+':TL:'+body)
   else{
     assert.equal(r.rc,1,file)
     assert.equal(r.cabinetId,body)
     assert.equal(r.cabinetVersion,v2?2:1)
     assert.equal(r.mask,file==='longWarp'?11:/^(miss|warp)/.test(file)?15^(1<<Number(file.at(-1))):15)
     assert.equal(r.corners.length,r.mask===15?4:3)
     assert.equal(raw.filter(Boolean).length,13)
     assert.deepEqual(raw,baseline)
   }
   const result=cabinetFromCode(single?r.raw:r.cabinetId,(s,m)=>{
     assert.equal(s,v2?payload:cabinet)
     return readCabinet(s,m)
   },dir,{photos:[]},single,r.cabinetVersion)
   assert.equal(result.form?.cabinet,cabinet)
 }else{
   assert.equal(r.rc,file==='two'?-1:-2)
   assert.equal(r.issue,({two:-1,duplicate:1,invalid:-2,mirror:-3,mixed:-4,collision:-4,old:-4})[file])
   assert.equal(r.cabinetId,'')
   assert.equal(raw.length,0)
 }
 }catch(error){failures.push([file,error.message.slice(0,160)])}
}
for(const text of ['0:test','1:柜A','4:AH01','09:X','9:'+'8'.repeat(2),'x:AH01data']){
 assert(cabinetFromCode(text,readCabinet,[],{photos:[]},false,2).error)
}
assert.deepEqual(failures,[])

