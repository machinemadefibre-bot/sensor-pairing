import fs from 'node:fs'
import assert from 'node:assert/strict'
import {createReader} from '../../uni-x/src/domain/scan.js'
import {liveTray} from '../../uni-x/src/domain/tray.js'

const reader=createReader(new WebAssembly.Module(fs.readFileSync(process.argv[2])))
const spec=JSON.parse(fs.readFileSync('uni-x/src/domain/defaults.json')).t_mold_spec[0]
const mold={corners:Object.values(spec.corner_tags_json),roi:[null,...Object.values(spec.slot_roi_json)]}
const targets=mold.roi.slice(1).map((_,i)=>({i:i+1,j:i+1}))
const judge=first=>liveTray(reader.C,targets,first,()=>({key:'AH01',label:'AH01'}),()=>true)
const axes=[1,0,0,0,1,0,0,0,1]
async function scan(name,lock){
  const data=fs.readFileSync('out/tray/'+name+'.gray')
  return reader.scanLive(data.subarray(8),data.readUInt32LE(0),data.readUInt32LE(4),mold,targets,
    undefined,undefined,lock,1400,[...axes,...axes])
}
const full=await scan('full')
const step=judge(null)
const first=step(full,4300,5120)
assert.equal(first.action,'done')
assert.equal(first.scanned,(15<<25)|8190)
const matches=first.points.map(([x,y,,,i])=>[i,x,y])
const partial=await scan('two',{...first.lock,matches})
assert.equal(partial.tracked,true)
const next=step(partial,4300,5120,matches)
assert.deepEqual(next.snapshot.batch,first.snapshot.batch)
const code=full.batch[0]
const changed={...full,batch:[{...code,raw:code.raw+'!'}]}
const conflict=step(changed,4300,5120)
assert.equal(conflict.snapshot.batch[0].multiple,1)
assert.equal(step(full,4300,5120).scanned&2,0)
const second=judge(["",...full.batch.map(b=>b.raw)])
assert.equal(second(full,4300,5120).action,'swap')
assert.equal(second(changed,4300,5120).scanned,15<<25|2)
const resume=judge()
const start=resume({...full,batch:full.batch.slice(0,7)},4300,5120)
const gap=resume({rc:-1,mask:0,corners:[]},4300,5120,null)
assert.equal(gap.action,'hold')
assert.equal(gap.scanned,start.scanned)
assert.equal(resume({...partial,matched:0},4300,5120,matches).action,'hold')
const recovered=await scan('two',gap.lock)
assert.equal(recovered.tracked,true)
const done=resume(recovered,4300,5120)
assert.equal(done.action,'done')
assert.deepEqual(done.snapshot.batch,first.snapshot.batch)
console.log('live registration, conflict, swap and loss passed')
