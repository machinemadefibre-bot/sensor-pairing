import {pairingSnapshot} from "../contracts/ports.js"
import {kinds,typeNames} from "../domain/catalog.js"
import {pairingCore,pairingCodecs} from "../domain/pairing.js"
import {withBuffer,readText,decodeText} from "./data.js"

const labels = new Map(kinds.map((code,i) => [code,typeNames[i]]))
const templateKey = row => row.catalog_revision + ":" + row.template_id

// Wasm32 cell layout is three words followed by the shared UTF-8 payload.
// Preserve null, missing and numeric kinds for Excel typing and column widths.
function withCells(C, values, use) {
  const {encoder} = pairingCodecs()
  const start = 12*values.length
  let size = start
  for (const v of values) if (v != null) size += String(v).length*3
  return withBuffer(C,Math.max(1,size),(ptr,bytes) => {
    const words = new Uint32Array(C.memory.buffer,ptr,values.length*3)
    let pos = start, i = 0
    for (const value of values) {
      const text = value == null ? "" : String(value)
      const offset = pos
      for (let j=0; j<text.length; j++) {
        const c = text.charCodeAt(j)
        if (c < 128) bytes[pos++] = c
        else {
          pos += encoder.encodeInto(text.slice(j),bytes.subarray(pos)).written
          break
        }
      }
      words[i++] = ptr+offset
      words[i++] = pos-offset
      words[i++] = value === null ? 2 : value === undefined ? 3 : typeof value === "number" ? 1 : 0
    }
    return use(ptr)
  })
}

function render(C, data, format) {
  const {t_cabinet:cabinets,t_project_room:rooms,t_pairing_point:points} = data
  const meta = C.external_serialization_callerThread_borrowed_char_functionPtrConst_result_acquirePlan_byte(format,cabinets.length)
  if (!meta) throw Error("内存不足")
  const plan = JSON.parse(readText(C,meta))
  const output = (split = 0) => {
    const ptr = C.external_serialization_callerThread_borrowed_char_functionPtrConst_result_acquireOutput_byte() >>> 0
    const size = C.external_serialization_callerThread_x_uint32T_function_length_acquireOutput_byte() >>> 0
    return decodeText(C,ptr+split,size-split) + (split ? decodeText(C,ptr,split) : "")
  }
  const parts = [rooms[0].project_name,rooms[0].room_name,cabinets[0].cabinet_no]
  if (!withCells(C,parts,p => C.external_serialization_callerThread_x_int_function_result_encodeFileName_x(format,cabinets.length,p)))
    throw Error("内存不足")
  const name = output()
  if (plan.json) return [name,plan.mime,JSON.stringify(data)]

  function sheet(index, values) {
    const split = withCells(C,values,p => C.external_serialization_callerThread_x_uint32T_function_offset_encodeSheet_byte(
      index,format,p,values.length)) >>> 0
    if (split === 0xffffffff) throw Error("内存不足")
    return output(split)
  }

  const byId = new Map(cabinets.map(c => [c.cabinet_id,c]))
  const values = []
  for (const p of points) {
    const c = byId.get(p.cabinet_id)
    const position=p.face?p.position:p.point_name
    values.push(p.cabinet_no??c.cabinet_no,c.cabinet_name,p.slot_code,position,p.phase,p.device_id,
      p.part?[p.part,p.spec].filter(Boolean).join(" "):labels.get(p.device_type) ?? p.device_type,c.receiver??c.collector_id,p.reg_addr,p.warn_temp,p.alarm_temp)
  }
  const first = sheet(0,values)
  if (plan.csv) return [name,plan.mime,first]

  const {files,sheets} = plan
  files[sheets[0]] = first
  const room = new Map(rooms.map(r => [r.room_id,r]))
  const templates = new Map(data.t_point_template.map(t => [templateKey(t),t.template_name]))
  const location = new Map()
  const byReceiver = new Map()
  for(const point of points)if(point.cabinet_no){
    if(!byReceiver.has(point.cabinet_id))byReceiver.set(point.cabinet_id,new Map())
    const cabinets=byReceiver.get(point.cabinet_id)
    cabinets.set(point.cabinet_no,(cabinets.get(point.cabinet_no)??0)+Number(point.installed??(!point.skipped&&point.slot_order<=byId.get(point.cabinet_id).installed)))
  }
  values.length = 0
  for (const c of cabinets) {
    const r = room.get(c.room_id)
    const group=byReceiver.get(c.cabinet_id)
    location.set(c.cabinet_id,[r.project_name,r.room_name,group?[...group.keys()].join("、"):c.cabinet_no])
    for(const [number,installed] of group??[[c.cabinet_no,c.installed]]){
      values.push(r.project_name,r.room_name,r.voltage_level,number,c.cabinet_name,
        c.cabinet_type,c.collector_id,c.comm_addr,c.base_addr,templates.get(templateKey(c)),installed)
    }
  }
  files[sheets[1]] = sheet(1,values)
  values.length = 0
  for (const e of data.t_operation_log)
    values.push(e.operator,e.operated_at,...location.get(e.cabinet_id),e.action,"","","","")
  for (const p of points) {
    if (C.external_serialization_callerThread_x_int_function_result_includePoint_x(!!p.note,p.verify_mode === "整盘")){
      const [project,room,cabinet]=location.get(p.cabinet_id)
      values.push(p.operator,p.paired_at,project,room,p.cabinet_no??cabinet,plan.lock,p.slot_code,p.verify_mode,p.note,p.raw_code)
    }
  }
  files[sheets[2]] = sheet(2,values)
  return [name,plan.mime,JSON.stringify(files)]
}

export function exportFiles(store, records, format, host = globalThis.Host) {
  const data = pairingSnapshot(store,records.map(record => record.cabinet_id))
  if (!data) return false
  const C = pairingCore()
  let file
  try {
    file = render(C,data,format)
  } finally {
    C.external_serialization_callerThread_x_void_function_x_releaseWorkbook_x()
  }
  host.save(...file)
  return true
}
