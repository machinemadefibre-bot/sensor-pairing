import {fixture} from "../storage-fixture.mjs"
import init from "../../uni-x/src/static/sql-wasm.js"
import {openStore} from "../../uni-x/src/storage/index.js"
import {exportFiles} from "../../uni-x/src/platform/export.js"
import {pairingSnapshot} from "../../uni-x/src/contracts/ports.js"
import {readFileSync, mkdirSync, writeFileSync, existsSync} from "node:fs"
import {fileURLToPath} from "node:url"
import {strict as assert} from "node:assert"
import os from "node:os"

const out = fileURLToPath(new URL("../../out/ports/", import.meta.url))
mkdirSync(out,{recursive:true})
const seed = JSON.parse(readFileSync(new URL("../../uni-x/src/domain/defaults.json", import.meta.url)))
const compare = process.argv.includes("--compare")
const legacy = compare && existsSync(out+"baseline/platform/export.js")
    ? (await import("../../out/ports/baseline/platform/export.js")).exportFiles : null
const count = 100, sample = fixture(count)
for (const [i, r] of sample.records.entries()) {
  r.voltage_level="10 kV"
  r.cabinet_type="KYN28"
  r.comm_addr=String(i+1).padStart(3,"0")
}
sample.records[0].points[8].note = '复核 "&" <电缆头>'
sample.records[0].points[8].mode = "补扫"
sample.records[0].events.push({action:"B3 补扫",at:sample.records[0].pairedAt})
await init({useOldExtensionFunctions:false})
globalThis.initSqlJs = init
let image,body
const store = await openStore({
  read:()=>JSON.stringify(sample),readDatabase:()=>image??"",
  writeDatabase:v=>{image=v;return true}
},{},seed)
globalThis.Host = {save:(name,mime,text)=>{body = text}}
const records = store.state.records
const all = records.map(r=>r.cabinet_id)
const snapshot = pairingSnapshot(store,all)
assert.equal(snapshot.t_cabinet.length,count)
assert.equal(snapshot.t_pairing_point.length,count*12)
const groups = [records.slice(0,1), records.filter(r=>r.room===records[0].room), records]
const formats = ["workbook","csv","json"]
function med(run) {
  for(let i=0;i<3;i++)run()
  const times=[]
  for(let i=0;i<13;i++){
    const t0=performance.now()
    run()
    times.push(performance.now()-t0)
  }
  return Number(times.sort((a,b)=>a-b)[6].toFixed(3))
}
const rows=[]
for(const selected of groups) {
  const ids = selected.map(r=>r.cabinet_id)
  const scoped = pairingSnapshot(store,ids)
  assert.equal(scoped.t_pairing_point.length,12*selected.length)
  assert.equal(scoped.t_project_room.length,selected.length<=20?1:5)
  const fake = {snapshot:()=>scoped}
  const query = med(()=>pairingSnapshot(store,ids))
  for(const [i,fmt] of formats.entries()) {
    const run = (fn,storage)=>fn(storage, selected, i)
    const before = legacy ? med(()=>run(legacy,fake)) : undefined
    const baseline = body
    const encode = med(()=>run(exportFiles,fake))
    if (legacy) {
      if(fmt==="json")assert.deepEqual(JSON.parse(body),JSON.parse(baseline))
      else assert.equal(body,baseline)
    }
    const bytes = Buffer.byteLength(body)
    const total = med(()=>run(exportFiles,store))
    rows.push({cabinets:selected.length,fmt,before_ms:before,encode_ms:encode,query_ms:query,total_ms:total,bytes})
    if(selected.length===20)writeFileSync(out+fmt+".txt",body)
  }
}
const result = {node:process.version, cpu:os.cpus()[0].model, platform:process.platform,
  sample:"3 warmup + 13 measurements, median ms, SQL.js + in-memory host",rows}
console.log(JSON.stringify(result,null,2))
writeFileSync(out+(legacy?"compare":"benchmark")+".json",JSON.stringify(result,null,2))
store.close()
