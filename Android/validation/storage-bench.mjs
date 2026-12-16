import init from "../uni-x/src/static/sql-wasm.js"
import seed from "../uni-x/src/domain/defaults.json" with {type:"json"}
import {openStore} from "../uni-x/src/storage/index.js"
import {fixture,patched} from "./storage-fixture.mjs"
import assert from "node:assert/strict"

const now = () => performance.now()
const ms = value => Number(value.toFixed(2))
const median = values => ms([...values].sort((a,b)=>a-b)[Math.floor(values.length/2)])
const times = (n,op) => Array.from({length:n},(_,i)=>{const t = now();op(i);return now()-t})
function memory() {
  global.gc?.()
  const {heapUsed,external,rss} = process.memoryUsage()
  return {heapUsed,external,rss}
}
const input = JSON.stringify(fixture())
let image = Buffer.alloc(0), writes = 0, traffic = 0
const host = {
  readDatabase: () => image.toString("base64"), read: () => input,
  writeDatabasePages(s) {image=patched(image,s);writes++;traffic+=s.length;return true},
  writeDatabase(s) {image=Buffer.from(s,"base64");writes++;traffic+=s.length;return true}
}
const startMem = memory(), start = now()
await init({useOldExtensionFunctions:false})
globalThis.initSqlJs = init
const loaded = now()
const open = () => openStore(host,{},seed)
let store = await open()
const migrated = now()
const imageSize = image.length
store.close()
const reboot = []
for (let i=0;i<5;i++) {
  const t=now()
  store = await open()
  reboot.push(now()-t)
  if (i<4) store.close()
}
const loadedMem = memory(), state = store.state
const ids = state.records.map(r=>r.cabinet_id)
assert.equal(store.snapshot(ids).t_pairing_point.length,1200)
const one = times(25,()=>store.snapshot([ids[0]]))
const all = times(5,()=>store.snapshot(ids))
const initialWrites = writes
const noop = times(20,()=>assert(store.save(state)))
const idleWrites = writes-initialWrites
traffic=0
const save = times(100,i=>{
  const r=state.records[0]
  r.installed=i%2?0:1
  r.events.push({action:r.installed?"A1 装柜":"撤回装柜",at:new Date().toISOString()})
  assert(store.save(state))
})
const finalMem = memory()
store.close()
store = await open()
assert.deepEqual(store.state.records,state.records)
console.log(JSON.stringify({
  node:process.version,host:"Memory, base64 page bridge",size:{legacyBytes:Buffer.byteLength(input),dbBytes:imageSize,endBytes:image.length,base64CharsPerEdit:traffic/100},
  writes, idleWrites, timeMs:{wasm:ms(loaded-start),migration:ms(migrated-loaded),reopenMedian:median(reboot),readOneMedian:median(one),
    read100Median:median(all),noopMedian:median(noop),saveMedian:median(save),saveFirst20Median:median(save.slice(0,20)),
    saveLast20Median:median(save.slice(-20)),saveP95:ms([...save].sort((a,b)=>a-b)[94])},
  bytes:{startMem,loadedMem,finalMem}
},null,2))
store.close()
