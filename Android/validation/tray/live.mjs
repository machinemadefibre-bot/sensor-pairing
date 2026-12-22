import fs from 'node:fs'
import assert from 'node:assert/strict'
import {createReader} from '../../uni-x/src/domain/scan.js'
import {liveTray} from '../../uni-x/src/domain/tray.js'

const reader=createReader(new WebAssembly.Module(fs.readFileSync(process.argv[2])))
const spec=JSON.parse(fs.readFileSync('uni-x/src/domain/defaults.json')).t_mold_spec[0]
const mold={corners:Object.values(spec.corner_tags_json),roi:Object.values(spec.slot_roi_json)}
const targets=mold.roi.map((_,i)=>({i,j:i}))
const judge=first=>liveTray(reader.C,targets,first,()=>({key:'AH01',label:'AH01'}),()=>true)
const axes=[1,0,0,0,1,0,0,0,1]
async function scan(name,lock){
  const data=fs.readFileSync('out/tray/'+name+'.gray')
  return reader.scanLive(data.subarray(8),data.readUInt32LE(0),data.readUInt32LE(4),mold,targets,
    undefined,undefined,lock,1400,[...axes,...axes])
}
const full=await scan('full')
const step=judge(null)
const first=step(full,1500,2000)
assert.equal(first.action,'done')
assert.equal(first.scanned,131071)
const matches=first.points.map(([x,y,,,i])=>[i,x,y])
const partial=await scan('two',{...first.lock,matches})
assert.equal(partial.tracked,true)
const next=step(partial,1500,2000,matches)
assert.deepEqual(next.snapshot.batch,first.snapshot.batch)
const code=full.batch[1]
const changed={...full,batch:[{...code,raw:code.raw+'!'}]}
const conflict=step(changed,1500,2000)
assert.equal(conflict.snapshot.batch[1].multiple,1)
assert.equal(step(full,1500,2000).scanned&2,0)
const second=judge(full.batch.map(b=>b.raw))
assert.equal(second(full,1500,2000).action,'swap')
assert.equal(second(changed,1500,2000).scanned,15<<13|2)
step({rc:-1,mask:0,corners:[]},1500,2000)
assert.equal(step(partial,1500,2000,matches).action,'next')
console.log('live registration, conflict, swap and loss passed')
