import {pairingCore} from "../domain/pairing.js"
import {readText} from "../platform/data.js"
import {schemaVersion} from "./catalog.js"

// The store returns a relational projection, never an editable UI draft.
export function pairingSnapshot(store, cabinetIds) {
  const ids = new Set(cabinetIds)
  const selected = Array.from(ids)
  if (!selected.length || selected.some(id => !id)) return null
  const snapshot = store.snapshot(selected)
  const cabinets = snapshot.t_cabinet
  if (cabinets.length !== ids.size || !cabinets.every(c => ids.delete(c.cabinet_id))) return null
  // Keep the ledger order, independent of the database's UUID index order.
  if (selected.length > 1) {
    const order = new Map(selected.map((id,i) => [id,i]))
    const compare = (a,b) => order.get(a.cabinet_id) - order.get(b.cabinet_id)
    cabinets.sort(compare)
    snapshot.t_pairing_point.sort(compare)
    snapshot.t_operation_log.sort(compare)
  }
  const C = pairingCore()
  const data = {schema_version:schemaVersion}
  for (const table of readText(C,C.external_storage_callerThread_borrowed_char_functionPtrConst_result_acquireSnapshotField_x()).split(" "))
    data[table] = snapshot[table]
  return data
}

export function createPorts(store, adapters = {}) {
  function adapter(name) {
    if (typeof adapters[name] !== "function") {
      throw Object.assign(new Error("未配置接口 " + name), {code:"NOT_CONFIGURED"})
    }
    return adapters[name]
  }
  function snapshot(ids) {
    const data = pairingSnapshot(store, ids)
    if (!data) throw Object.assign(new Error("未找到所选点表"), {code:"NOT_FOUND"})
    return data
  }
  async function synchronize() {
    const send = adapter("sync")
    const confirmed = []
    for (const {event_id, cabinet_id, revision} of store.pending()) {
      const data = pairingSnapshot(store, [cabinet_id])
      if (!data || data.t_cabinet[0].revision !== revision) continue
      const ack = await send({event_id, cabinet_id, revision, snapshot:data})
      if (pairingCore().external_storage_callerThread_x_int_function_result_acceptReceipt_x(
        ack?.accepted === true,ack?.event_id === event_id,
        ack?.cabinet_id === cabinet_id,ack?.revision === revision) && store.ack(event_id)) {
        confirmed.push(event_id)
      }
    }
    return confirmed
  }
  return {
    snapshot, synchronize,
    recognize: input => adapter("recognize")(input),
    project: project_id => adapter("project")({project_id}),
    publish: ids => adapter("publish")(snapshot(ids)),
    webhook: (event_id, ids) => adapter("webhook")({event_id, snapshot:snapshot(ids)}),
    configure: (cabinet_id, profile) => adapter("configure")({profile, snapshot:snapshot([cabinet_id])}),
    install: artifact => adapter("install")(artifact),
    share: file => adapter("share")(file)
  }
}
