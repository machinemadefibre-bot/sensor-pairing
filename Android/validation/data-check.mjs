import "./bind.mjs"
import assert from "node:assert/strict"
import {randomFillSync} from "node:crypto"
import {pairingCore,bindPairing} from "../uni-x/src/domain/pairing.js"
import {fixture,patched} from "./storage-fixture.mjs"
import init from "../uni-x/src/static/sql-wasm.js"
import defaults from "../uni-x/src/domain/defaults.json" with {type:"json"}

const C=pairingCore()
// Prepare the host services, then load the portable modules without web globals.
const SQL=await init({useOldExtensionFunctions:false})
const codecs={encoder:new TextEncoder(),decoder:new TextDecoder("utf-8",{ignoreBOM:true})}
for(const name of ["crypto","TextEncoder","TextDecoder","atob","btoa"]) {
  delete globalThis[name]
  assert.equal(globalThis[name],undefined)
}
let entropy
bindPairing(C,codecs,bytes=>{entropy=randomFillSync(bytes).slice()})
const {withBuffer}=await import("../uni-x/src/platform/data.js")
const {exportFiles}=await import("../uni-x/src/platform/export.js")
const {openStore}=await import("../uni-x/src/storage/index.js")
const {shotContext}=await import("../uni-x/src/domain/recovery.js")
let image=""
const host={readDatabase:()=>image,writeDatabase:s=>{image=s;return true}}
const database={sqlite:()=>SQL,encode:v=>Buffer.from(v).toString("base64"),decode:v=>Buffer.from(v,"base64")}
const ledger=await openStore(host,fixture(1),defaults,database)
const id=ledger.state.records[0].cabinet_id
assert.match(id,/^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/)
const shot=shotContext(ledger.state.draft,"all",ledger.revision())
assert.equal(shot.tag,new Uint32Array(entropy.buffer).join("-"))
ledger.close()
const restored=await openStore(host,null,defaults,database)
assert.equal(restored.state.records[0].cabinet_id,id)
restored.close()
for (let n=512; n<=65536; n*=2) {
  const before=Buffer.alloc(3*n)
  before.writeUInt16BE(n===65536?1:n,16)
  for (const count of [2,3,4]) {
    const after=Buffer.alloc(n*count)
    before.copy(after)
    after[n-1]=1
    after[after.length-1]=2
    const offset=before.length+C.external_storage_callerThread_x_uint32T_function_offset_acquireImage_byte(after.length)
    withBuffer(C,offset+after.length,(ptr,bytes)=>{
      bytes.set(before)
      bytes.set(after,offset)
      const size=C.external_storage_callerThread_x_uint32T_function_length_encodePageDelta_byte(ptr,before.length,after.length)
      const packet=Buffer.from(bytes.subarray(before.length,before.length+size))
      assert.equal(size,28+2*(n+4))
      assert.equal(packet.readUInt32BE(24),0)
      assert.equal(packet.readUInt32BE(28+n),count-1)
      assert.deepEqual(patched(before,packet.toString("base64")),after)
    })
  }
}

const cabinet={cabinet_id:"c",cabinet_no:"=1",room_id:"r",cabinet_name:'"柜"'}
const rows={
  t_project_room:[{room_id:"r",project_name:"a/b",room_name:"x*y"}],
  t_cabinet:[cabinet], t_point_template:[], t_operation_log:[],
  t_pairing_point:[{cabinet_id:"c",slot_code:"A1",phase:"A",device_id:"001",
    point_name:"\0α😀<&'\x01",reg_addr:2,warn_temp:0,alarm_temp:null,verify_mode:"补扫"}]
}
const saved=[]
const save=(name,mime,body)=>saved.push({name,mime,body})
for (const format of [0,1,2]) assert(exportFiles({snapshot:()=>rows},[cabinet],format,{save}))
assert.equal(saved[1].name,"a_b-x_y-=1-测温点表.csv")
assert(saved[1].body.startsWith("\uFEFF"))
assert(saved[1].body.includes(`"'=1 ""柜"""`))
assert(saved[1].body.includes("\0α😀<&'\x01"))
const files=JSON.parse(saved[0].body)
const sheet=files["xl/worksheets/sheet1.xml"]
for (const text of ["α😀&lt;&amp;&#39;","<v>2</v>","0/℃","A相"]) assert(sheet.includes(text))
assert(files["xl/worksheets/sheet3.xml"].includes("锁定点位"))
assert.deepEqual(JSON.parse(saved[2].body).t_pairing_point,rows.t_pairing_point)
console.log("WTP 24 round trips, injected SQL, UUID, shot token, CSV and OOXML without web globals passed")
