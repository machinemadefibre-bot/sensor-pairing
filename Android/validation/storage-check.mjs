import assert from "node:assert/strict"
import {readFileSync} from "node:fs"
import init from "../uni-x/src/static/sql-wasm.js"
import seed from "../uni-x/src/domain/defaults.json" with {type:"json"}
import {openStore} from "../uni-x/src/storage/index.js"
import {fixture,patched} from "./storage-fixture.mjs"

const SQL = await init({useOldExtensionFunctions:false})
globalThis.initSqlJs = init
const open = host => openStore(host,fixture(0),seed)
function file(legacy, image) {
  return {
    legacy, image, fail:false, reads:0, writes:0,
    readDatabase(){return this.image?.toString("base64") ?? ""},
    read(){this.reads++; return this.legacy},
    writeDatabase(s){return this.replace(Buffer.from(s,"base64"))},
    writeDatabasePages(s){return this.replace(patched(this.image,s))},
    replace(bytes){
      if (this.fail) return false
      this.writes++
      this.image = bytes
      return true
    }
  }
}

// 1.1.2 retains an imported row even after the same cabinet has been signed off.
// Verify nested fields by independent source traversal, including sparse points.
function retained(before, after) {
  if (before === null || typeof before !== "object") return assert.equal(after,before)
  if (Array.isArray(before)) assert.equal(after.length,before.length)
  for (const key of Object.keys(before)) retained(before[key],after[key])
}
async function migrate(text) {
  const f = file(text)
  const failed = file(text)
  failed.fail = true
  await assert.rejects(open(failed))
  assert.equal(failed.writes,0)
  assert.equal(failed.legacy,text)
  const old = JSON.parse(text)
  let s = await open(f)
  retained(old,s.state)
  const before = s.snapshot()
  assert(s.save(s.state))
  s.close()
  f.legacy = "{"
  s = await open(f)
  assert.deepEqual(s.snapshot(),before)
  retained(old,s.state)
  assert.deepEqual([f.reads,f.writes],[1,1])
  const native = new SQL.Database(f.image)
  assert.deepEqual(native.exec("PRAGMA foreign_key_check"),[])
  assert.equal(native.exec("PRAGMA integrity_check")[0].values[0][0],"ok")
  native.close()
  return [s,f]
}
if (process.argv[2]) {
  const [s] = await migrate(readFileSync(process.argv[2],"utf8"))
  console.log("APK migration",s.state.records.map(r=>[r.cabinet,r.installed]),s.state.draft.cabinet)
  s.close()
}
for (const bad of [file("{"),file("{}"),file(null),file("",Buffer.from("bad sqlite"))]) {
  await assert.rejects(open(bad))
  assert.equal(bad.writes,0)
}
const old = fixture(2)
const r = old.records[0]
for (const {points} of old.records) for (const p of points) {
  p.id = r.points[p.slot==="GW" ? 0 : 1].id
  p.raw = "YT|" + p.type.slice(0,2) + "|" + p.id
}
r.points[1].note = "人工复核"
r.finish = "finish.jpg"
r.config[1] = {phase:"A",label:"触臂",type:1,offset:0}
old.queue.push({project:r.project,room:r.room,cabinet:r.cabinet,name:"清单原名"})
old.draft = {...old.draft,cabinet:r.cabinet,points:[null,{raw:"复核中"}],photos:["draft.jpg"]}
old.paused.push({...old.draft,cabinet:"AH03",pass:1,stage:"second",events:[{at:r.pairedAt,action:"第一盘"}]})
old.intent = "finish"
old.selected = 0
const [store,f] = await migrate(JSON.stringify(old))
assert.equal(store.state.queue[0].cabinet_id,store.state.records[0].cabinet_id)
assert.equal(store.state.draft.catalog_revision,1)
const ids = store.state.records.map(r=>r.cabinet_id)
const signed = store.snapshot(ids)
assert.equal(signed.t_pairing_point.length,24)
assert(signed.t_pairing_point.every(p=>p.device_id===r.points[1].id))
assert(signed.t_cabinet.every(c=>c.collector_id===r.points[0].id))
assert.equal(signed.t_cabinet.length,2)
assert.equal(signed.t_point_template.length,2)
assert.equal(signed.t_pairing_point.find(p=>p.cabinet_id===ids[0]).note,"人工复核")
assert.equal(store.saveCatalog({t_point_template:[{...seed.t_point_template[0],mold_code:"no such mold"}]}),false)
assert.equal(store.revision(),1)
assert.equal(f.writes,1)
const updated = {...seed.t_point_template[5],template_name:"新模板"}
assert(store.saveCatalog({t_point_template:[updated]}))
assert.deepEqual(store.snapshot(ids),signed)
assert.deepEqual(store.catalog(1).t_point_template,seed.t_point_template)
assert.deepEqual(store.catalog().t_point_template[5],updated)
store.state.draft.cabinet = "AH04"
assert(store.save(store.state))
assert.notEqual(store.state.draft.cabinet_id,ids[0])
assert.deepEqual(store.snapshot(ids),signed)
store.close()
const reopened = await open(f)
assert.equal(reopened.revision(),2)
assert.deepEqual(reopened.snapshot(ids),signed)
assert.equal(reopened.state.draft.catalog_revision,1)
reopened.close()

// Bounded state model. Two cabinets share one room. Each component's absolute
// value is its revision, positive means waiting for ack, negative means synced.
// Explore both orderings of ack and edit, failure and reboot at every prefix.
const base = file(JSON.stringify(fixture(2)))
const initial = await open(base)
const keys = initial.state.records.map(r=>r.cabinet_id)
initial.close()
const states = new Map([["1,1",base.image]])
let transitions = 0
for (const [key,image] of states) {
  const current = key.split(",").map(Number)
  for (const i of [0,1]) {
    const actions = ["ack1","ack2","rejectAck","rejectEdit","reboot"]
    if (Math.abs(current[i])===1) actions.push("edit")
    for (const action of actions) {
      const host = file(null,image)
      const s = await open(host)
      const expected = current.slice()
      host.fail = action.startsWith("reject")
      if (action==="edit" || action==="rejectEdit") {
        s.state.records[i].installed++
        assert.equal(s.save(s.state),!host.fail)
        if (!host.fail) expected[i]=2
      } else if (action!=="reboot") {
        const delivered = action==="rejectAck" ? Math.abs(current[i]) : Number(action.at(-1))
        const accept = delivered===current[i] && !host.fail
        assert.equal(s.ack(keys[i]+":"+delivered),accept)
        if (accept) expected[i] = -delivered
      }
      const check = db => {
        const pending = db.pending().map(e=>e.event_id).sort()
        const events = keys.flatMap((id,j) => expected[j]>0 ? [id+":"+expected[j]] : []).sort()
        assert.deepEqual(pending,events)
        const snap = db.snapshot(keys)
        assert.equal(snap.t_project_room[0].sync_status,events.length?"pending":"synced")
        assert.deepEqual(db.state.records.map(r=>r.installed),expected.map(v=>Math.abs(v)-1))
        assert.deepEqual(db.state.records.map(r=>r.revision),expected.map(Math.abs))
      }
      check(s)
      s.close()
      const after = await open(host)
      check(after)
      after.close()
      assert.equal(host.reads,0)
      if (expected.join()===key) assert.strictEqual(host.image,image)
      if (!states.has(expected.join())) states.set(expected.join(),host.image)
      transitions++
    }
  }
}
assert.equal(states.size,16)
console.log("STORAGE_PASS",states.size,"states",transitions,"transitions")
