import "../bind.mjs"
import {strict as assert} from "node:assert"
import {readFileSync} from "node:fs"
import {fixture} from "../storage-fixture.mjs"
import init from "../../uni-x/src/static/sql-wasm.js"
import {openStore} from "../../uni-x/src/storage/index.js"
import {readCatalog} from "../../uni-x/src/contracts/catalog.js"
import {compileCatalog} from "../../uni-x/src/domain/catalog.js"
import {createPorts, pairingSnapshot} from "../../uni-x/src/contracts/ports.js"
import {exportFiles} from "../../uni-x/src/platform/export.js"

// Exhaust the guards of the actual sync routine. Each boolean is one equality class.
let count = 0, deleted = 0, sent = 0
for (let mask = 0; mask < 128; mask++) {
  const [sameRequest, accepted, sameEvent, sameCabinet, sameRevision, stillCurrent, durable] =
    Array.from({length:7}, (_,i) => (mask & (1<<i)) !== 0)
  const event = {event_id:"E",cabinet_id:"K",revision:1}
  let active = event.event_id
  const store = {
    pending:()=>[event],
    snapshot:()=>({t_cabinet:[{cabinet_id:"K",revision:sameRequest?1:2}]}),
    ack:id=>{
      if (id !== active || !durable) return false
      active = null
      return true
    }
  }
  const done = await createPorts(store,{async sync(request) {
    sent++
    assert.equal(request.cabinet_id,"K")
    if (!stillCurrent) active = "new"
    return {accepted, event_id:sameEvent?"E":"bad", cabinet_id:sameCabinet?"K":"other",
      revision:sameRevision?1:2}
  }}).synchronize()
  const ok = mask===127
  assert.deepEqual(done, ok ? ["E"] : [])
  assert.equal(active,ok?null:(sameRequest&&!stillCurrent?"new":"E"))
  deleted += done.length
  count++
}
assert.deepEqual([sent,deleted],[64,1])

// Real WASM/SQLite. Identical cabinet numbers across room & project, plus a late ACK.
const sample = fixture(4)
for (const r of sample.records) r.cabinet = "AH01"
sample.records[1].room = "配电室 2"
sample.records[2].project = "北站"
sample.records[2].comm_addr = "003"
Object.assign(sample.records[3],{room:"配电室 2",cabinet:"AH02"})
const receiver_ids = ["009007199254740993001","001"]
for (const i of [0,2,3]) sample.records[i].points[0].id = receiver_ids[1]
sample.records[1].points[0].id = receiver_ids[0]
sample.records[0].points[1].id = "0000009876543210123456789"
const defaults = readFileSync(new URL("../../uni-x/src/domain/defaults.json", import.meta.url), "utf8")
const seed = readCatalog(defaults)
assert(seed)
const rule = seed.t_qr_rule[0]
assert.equal(readCatalog('{"schema_version":"1.0","t_qr_rule":[]}'),null)
assert.equal(readCatalog(JSON.stringify({schema_version:"1.0",t_qr_rule:[rule,rule]})),null)
assert.equal(readCatalog(JSON.stringify({schema_version:"1.0",t_qr_rule:[{...rule,id_group:undefined}]})),null)
assert.equal(readCatalog('{"schema_version":"2.0"}'),null)
assert.equal(readCatalog("{"),null)
assert.equal(readCatalog(JSON.stringify({...JSON.parse(defaults), t_cabinet:[]})),null)
await init({useOldExtensionFunctions:false})
globalThis.initSqlJs = init
let image, writable=true
const host = {
  readDatabase:()=>image??"",
  writeDatabase:v=>{if(writable)image=v;return writable}
}
const store = await openStore(host,sample,seed)
const ids = store.state.records.map(r=>r.cabinet_id)
assert.equal(new Set(ids).size,sample.records.length)
for (const r of store.state.records) {
  const payload = pairingSnapshot(store,[r.cabinet_id])
  assert.equal(payload.t_project_room.length,1)
  assert.equal(payload.t_project_room[0].project_name,r.project)
  assert.equal(payload.t_project_room[0].room_name,r.room)
  assert.equal(payload.t_cabinet.length,1)
  assert.equal(payload.t_pairing_point.length,12)
  assert.deepEqual(payload.t_pairing_point.map(p=>p.device_id), r.points.slice(1).map(p=>p.id))
  const files = []
  globalThis.Host = {save:(name,mime,content)=>files.push({name,mime,content})}
  for (let i=0;i<3;i++)assert(exportFiles(store,[r],i))
  assert(files.every(file=>file.name.startsWith([r.project,r.room,r.cabinet].join("-"))))
  assert.deepEqual(JSON.parse(files[2].content),payload)
}
const offline = createPorts(store)
const project_id = store.state.draft.project_id
assert.equal(offline.gatewayAvailable(),false)
await assert.rejects(offline.sendGateway({project_id,receiver_ids}),{code:"NOT_CONFIGURED"})
const queued = store.pending(), batches = []
let lastReceipt
const gateway = createPorts(store,{gateway(frame,request_id) {
  // Independent known trailer for the compact, ordered 646-byte fixture.
  assert.deepEqual([...frame.slice(-2)],[0xec,0x01])
  batches.push(JSON.parse(new TextDecoder().decode(frame.subarray(0,-2))))
  lastReceipt = {accepted:true,request_id,crc16:0x01ec,receiver_ids:[...receiver_ids].reverse()}
  return lastReceipt
}})
assert.deepEqual(gateway.gatewayReceivers(),[...receiver_ids].reverse())
await assert.rejects(gateway.sendGateway({project_id:store.state.records[2].project_id,receiver_ids:["001"]}),{code:"NOT_FOUND"})
await assert.rejects(gateway.sendGateway({project_id,receiver_ids:["001","stale"]}),{code:"NOT_FOUND"})
assert.deepEqual(await gateway.sendGateway({project_id,receiver_ids:[...receiver_ids,"001"]}),receiver_ids)
const sensors = i => sample.records[i].points.slice(1).map(p => p.id)
assert.deepEqual(batches,[[{receiver_id:receiver_ids[0],sensor_ids:sensors(1)},
  {receiver_id:"001",sensor_ids:[...sensors(0),...sensors(3)]}]])
for (const reply of [()=>undefined,()=>true,()=>lastReceipt,ack=>({...ack,accepted:false}),
    ack=>({...ack,crc16:ack.crc16^1}),ack=>({...ack,receiver_ids:["001"]})]) {
  const retry = createPorts(store,{gateway:(_,request_id)=>reply({...lastReceipt,request_id})})
  await assert.rejects(retry.sendGateway({project_id,receiver_ids}),{code:"NOT_CONFIRMED"})
}
assert.deepEqual(store.pending(),queued)
await assert.rejects(offline.synchronize(),{code:"NOT_CONFIGURED"})
assert.throws(()=>offline.configure(ids[0],"test"),{code:"NOT_CONFIGURED"})
assert.throws(()=>offline.snapshot(["missing"]),{code:"NOT_FOUND"})
const [first,...others] = store.pending()
const mutate = () => {
  const r=store.state.records.find(r=>r.cabinet_id===first.cabinet_id)
  r.installed++
  assert(store.save(store.state))
}
const yes = request => ({...request,accepted:true})
assert.deepEqual(await createPorts(store,{sync:async request=>{
  if(request.event_id===first.event_id)mutate()
  return yes(request)
}}).synchronize(),others.map(e=>e.event_id))
const pending=store.pending()
assert.equal(pending.length,1)
assert.equal(pending[0].cabinet_id,first.cabinet_id)
assert(pending[0].revision>first.revision)
const online = createPorts(store,{sync:yes})
writable=false
assert.deepEqual(await online.synchronize(),[])
assert.deepEqual(store.pending(),pending)
writable=true
await assert.rejects(createPorts(store,{sync:async()=>{throw Error("interrupt")}}).synchronize(),/interrupt/)
assert.deepEqual(store.pending(),pending)
assert.deepEqual(await online.synchronize(),[pending[0].event_id])
assert.deepEqual(store.pending(),[])
store.close()
const restored=await openStore(host,fixture(0),seed)
assert.deepEqual(restored.pending(),[])
const config = new URL("../../../交付/接口与数据规范/catalog-patch.example.json",import.meta.url)
const patch = readCatalog(readFileSync(config,"utf8"))
assert(patch && restored.saveCatalog(patch))
const decode=compileCatalog(restored.catalog()).decode
assert.deepEqual(decode("DEMO:CLIP:00001928"),["00001928",1])
assert.equal(restored.snapshot(ids).t_cabinet[0].catalog_revision,1)
restored.state.records[3].points[1].id = ""
assert(restored.save(restored.state))
const incomplete = createPorts(restored,{gateway:()=>assert.fail("incomplete batch sent")})
await assert.rejects(incomplete.sendGateway({project_id,receiver_ids}),{code:"NOT_FOUND"})
restored.close()
console.log({count,sent,deleted,rooms:3,staleAck:"retained",ioFailure:"retained",restart:"confirmed",catalog:"mapped"})
