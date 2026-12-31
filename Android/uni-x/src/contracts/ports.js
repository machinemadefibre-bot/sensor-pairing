import {fillRandom,pairingCore,pairingCodecs} from "../domain/pairing.js"
import {readText,withBuffer} from "../platform/data.js"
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
  for (const table of readText(C,C.storage_get_snapshotField_bor_byte()).split(" "))
    data[table] = snapshot[table]
  return data
}

export function pairingEventId(cabinet_id, revision) {
  return cabinet_id+":"+revision
}

function accepted(ack, {event_id,cabinet_id,revision}) {
  return pairingCore().storage_accept_receipt(
    ack?.accepted === true,ack?.event_id === event_id,
    ack?.cabinet_id === cabinet_id,ack?.revision === revision)
}

let gatewayRequest
function nextGatewayRequest() {
  if (gatewayRequest == null) {
    const [high,low] = fillRandom(new Uint32Array(2))
    gatewayRequest = (high & 0xffff)*0x100000000 + low
  }
  return ++gatewayRequest
}

function gatewayFrame(batch) {
  const C = pairingCore(), text = JSON.stringify(batch)
  // UTF-8 uses at most three bytes per UTF-16 unit. Copy the completed frame before releasing Wasm memory.
  return withBuffer(C,3*text.length+2,(ptr,bytes) => {
    const {written} = pairingCodecs().encoder.encodeInto(text,bytes.subarray(0,-2))
    const crc16 = C.gateway_append_crc16(ptr,written)
    return {frame:bytes.slice(0,written+2),crc16}
  })
}

function gatewayAccepted(ack, requestId, crc16, ids) {
  if (ack?.accepted !== true || ack.request_id !== requestId || ack.crc16 !== crc16) return false
  const echoed = ack.receiver_ids
  if (echoed === undefined) return true
  if (!Array.isArray(echoed) || echoed.length !== ids.length) return false
  const confirmed = new Set(echoed)
  return ids.every(id => confirmed.has(id))
}

// The host owns origin, credentials and transport. Only the committed JSON leaves this port.
function pairingUpload(request) {
  return async event => {
    const {status,body} = await request({
      method:"POST",url:"/v1/pairing-events",
      headers:{"Content-Type":"application/json"},body:JSON.stringify(event)
    })
    if (status !== 200) throw Object.assign(new Error("配对上传失败"),{code:"UPLOAD_FAILED",status})
    return JSON.parse(body)
  }
}

export function createPorts(store, adapters = {}) {
  if (!adapters.sync && typeof adapters.request === "function")
    adapters = {...adapters,sync:pairingUpload(adapters.request)}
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
  let inFlight
  function synchronize() {
    if (!inFlight) inFlight = Promise.resolve().then(flush).finally(() => { inFlight = null })
    return inFlight
  }
  async function flush() {
    const send = adapter("sync")
    const confirmed = []
    for (const event of store.pending()) {
      const data = pairingSnapshot(store, [event.cabinet_id])
      if (!data || data.t_cabinet[0].revision !== event.revision) continue
      const ack = await send({...event,snapshot:data})
      if (accepted(ack,event) && store.ack(event.event_id)) confirmed.push(event.event_id)
    }
    return confirmed
  }
  function gatewayProjectId() {
    const id = store.state?.draft?.project_id
    return typeof id === "string" && id.trim() ? id : null
  }
  function gatewayReceivers() {
    const id = gatewayProjectId()
    return id ? store.gatewayReceivers(id) : []
  }
  async function sendGateway(selection) {
    const send = adapter("gateway")
    const projectId = selection?.project_id
    if (!projectId || projectId !== gatewayProjectId())
      throw Object.assign(new Error("请在当前项目重新选择收发器"),{code:"NOT_FOUND"})
    const selected = selection?.receiver_ids
    const ids = Array.isArray(selected) && selected.every(id => typeof id === "string" && id.trim()) ? [...new Set(selected)] : []
    const groups = new Map(ids.map(id => [id,new Set()]))
    for (const {collector_id,sensors_json:sensors,expected} of store.gatewayPoints(projectId,ids)) {
      if (!sensors.length || (expected != null && sensors.length !== expected) || sensors.some(id => !id?.trim()))
        throw Object.assign(new Error("收发器点表不完整"),{code:"NOT_FOUND"})
      const group = groups.get(collector_id)
      for (const id of sensors) group.add(id)
    }
    if (!ids.length || ids.some(id => !groups.get(id).size))
      throw Object.assign(new Error("未找到所选收发器"),{code:"NOT_FOUND"})
    const batch = ids.map(receiver_id => ({receiver_id,sensor_ids:[...groups.get(receiver_id)]}))
    const {frame,crc16} = gatewayFrame(batch)
    const requestId = nextGatewayRequest()
    const ack = await send(frame,requestId)
    if (projectId !== gatewayProjectId() || !gatewayAccepted(ack,requestId,crc16,ids))
      throw Object.assign(new Error("网关未确认"),{code:"NOT_CONFIRMED"})
    return ids
  }
  function bluetoothCabinets(room) {
    const {project_id,room_id} = room ?? {}
    return typeof project_id === "string" && typeof room_id === "string"
      ? store.roomCabinets(project_id,room_id) : []
  }
  async function sendBluetooth(selection) {
    const send = adapter("bluetooth")
    const {project_id,room_id,cabinet_ids} = selection ?? {}
    const target = Object.freeze({project_id,room_id})
    const available = new Set(bluetoothCabinets(target).map(row => row.cabinet_id))
    const ids = Array.isArray(cabinet_ids) ? Array.from(new Set(cabinet_ids)) : []
    if (!ids.length || ids.some(id => !available.has(id)))
      throw Object.assign(new Error("未找到所选点表"),{code:"NOT_FOUND"})
    const confirmed = []
    for (const cabinet_id of ids) {
      const data = snapshot([cabinet_id])
      const {revision} = data.t_cabinet[0]
      const event = {event_id:pairingEventId(cabinet_id,revision),cabinet_id,revision,snapshot:data}
      const ack = await send(pairingCodecs().encoder.encode(JSON.stringify(event)),target)
      if (!accepted(ack,event)) throw Object.assign(new Error("蓝牙发送未确认"),{code:"NOT_CONFIRMED"})
      confirmed.push(event.event_id)
    }
    return confirmed
  }
  return {
    snapshot, synchronize, bluetoothCabinets, sendBluetooth,
    gatewayProjectId, gatewayReceivers, sendGateway,
    gatewayAvailable: () => typeof adapters.gateway === "function",
    bluetoothAvailable: () => typeof adapters.bluetooth === "function",
    recognize: input => adapter("recognize")(input),
    project: project_id => adapter("project")({project_id}),
    publish: ids => adapter("publish")(snapshot(ids)),
    webhook: (event_id, ids) => adapter("webhook")({event_id, snapshot:snapshot(ids)}),
    configure: (cabinet_id, profile) => adapter("configure")({profile, snapshot:snapshot([cabinet_id])}),
    install: artifact => adapter("install")(artifact),
    share: file => adapter("share")(file)
  }
}
