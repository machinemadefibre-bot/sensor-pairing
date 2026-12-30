import {pairingCore,fillRandom} from "../domain/pairing.js"
import {kinds} from "../domain/catalog.js"
import {pairingEventId} from "../contracts/ports.js"
import {rows} from "./schema.js"

const stringify = JSON.stringify
const slot = i => "ABC"[(i-1)%3] + Math.ceil(i/3)
function id() {
  const bytes = fillRandom(new Uint8Array(16))
  bytes[6] = (bytes[6] & 15) | 64
  bytes[8] = (bytes[8] & 63) | 128
  const s = Array.from(bytes, b => b.toString(16).padStart(2,"0")).join("")
  return [s.slice(0,8),s.slice(8,12),s.slice(12,16),s.slice(16,20),s.slice(20)].join("-")
}
const json = value => value == null ? null : stringify(value)
const extra = obj => Object.keys(obj).length ? stringify(obj) : null

// Session, camera and UI state are separate from committed cabinet data.
function session(state) {
  const {records, draft, paused, queue, intent, selected, ...rest} = state
  return [json(intent), selected, extra(rest)]
}

function data(row) {
  const {project_id,room_id,cabinet_id,sync_status,revision,voltage_level,...value} = row
  return value
}

// New cabinet identities are derived from the current project/room/no, never an ID
// left on the form by a previous selection. Only identities read from SQLite are trusted.
export function frame(state, previous, reading = false) {
  const projects = new Map(), rooms = new Map(), cabinets = new Map(), work = new Map(), items = []
  const sessionValues = session(state)
  const sessionKey = stringify(sessionValues)
  function visit(section, r, position) {
    const project = r.project
    const key = stringify([project, r.room])
    const oldRoom = previous?.rooms.get(key)
    if (!projects.has(project)) projects.set(project, reading ? r.project_id : previous?.projects.get(project) ?? id())
    if (!rooms.has(key)) rooms.set(key, {
      key, id: reading ? r.room_id : oldRoom?.id ?? id(), projectId:projects.get(project),
      project, name:r.room, voltage:oldRoom?.voltage ?? null, sync:reading ? r.sync_status : oldRoom?.sync ?? "local"
    })
    const room = rooms.get(key)
    const locked = section === "records"
    const nativeKey = stringify([project, r.room, r.cabinet])
    const old = previous?.cabinets.get(nativeKey)
    const sig = stringify(data(r))
    const role = locked ? "paired" : section === "queue" ? "queued" : section
    let cabinet = cabinets.get(nativeKey)
    const error = pairingCore().external_storage_callerThread_x_int_function_result_validateRecord_x(
      locked,!!r.cabinet,!!cabinet?.locked)
    if (error) throw Error(error === 1 ? "台账缺少柜号" : "台账重复")
    if (r.cabinet) {
      const cabinetId = reading ? r.cabinet_id : old?.id ?? cabinet?.id ?? id()
      cabinet = {key:nativeKey, id:cabinetId, room, row:r, sig, role, locked, position, operator:r.operator,
        revision:reading ? r.revision : old?.revision ?? 0}
      cabinets.set(nativeKey, cabinet)
    }
    const level = r.voltage_level || null
    // The room is shared by all signed cabinets. Imported and unfinished
    // rows retain their own inputs in local_work, including on reopen.
    if (locked) {
      room.voltage = oldRoom?.signed ? oldRoom.voltage : level
      room.signed = true
    } else if (!room.signed) {
      const prior = previous?.work.get(section + position)
      const oldLevel = prior?.room.key === key ? prior.voltage : undefined
      const changed = oldLevel === undefined ? level : (oldLevel || null) !== level
      if (reading ? !room.voltage && level : changed) room.voltage = level
    }
    if (locked && reading) {
      cabinet.pointKey = stringify([r.points,r.photos,r.operator,r.pairedAt])
      cabinet.eventKeys = r.events.map(e => stringify(e))
    }
    const item = {section, position, row:r, room, cabinet, sig, voltage:r.voltage_level}
    if (!locked) work.set(section + position, item)
    items.push(item)
  }
  state.queue.forEach((r,i) => visit("queue",r,i))
  state.paused.forEach((r,i) => visit("paused",r,i))
  state.records.forEach((r,i) => visit("records",r,state.records.length-i-1))
  visit("draft",state.draft,0)
  // The signed-off row has precedence over a reopened form for the same cabinet.
  for (const item of items) {
    if (item.section === "records") cabinets.set(item.cabinet.key, item.cabinet)
  }
  return {projects,rooms,cabinets,work,items,sessionValues,sessionKey}
}

export function attach(frame) {
  for (const item of frame.items) {
    const {row, room, cabinet} = item
    row.project_id = room.projectId
    row.room_id = room.id
    row.cabinet_id = cabinet?.id ?? null
    row.sync_status = room.sync
    if (cabinet?.locked) {
      row.revision = cabinet.revision
      row.voltage_level = room.voltage ?? ""
    }
  }
}

function workValues(item) {
  const {project,room,cabinet,name,cabinet_type,comm_addr,catalog_revision,
    mode,base,operator,stage,pass,config,points,photos,events,...rest} = data(item.row)
  return [item.section,item.position,item.room.id,item.cabinet?.id,name,cabinet_type,comm_addr,
    item.row.voltage_level,catalog_revision,mode,base,operator,stage,pass,json(config),json(points),
    json(photos),json(events),extra(rest)]
}

function template(run, entry, version, catalog) {
  const r = entry.row
  if (r.layout || r.mode == null) return null
  const base = catalog(version).t_point_template[r.mode]
  if (!entry.locked || !r.config || !Object.keys(r.config).length) return base.template_id
  const map = {...base.slot_mapping_json}
  for (const [index, cfg] of Object.entries(r.config)) {
    const code = slot(Number(index))
    if (!map[code]) continue
    if (!cfg.type) delete map[code]
    else map[code] = {phase:cfg.phase,point_name:cfg.label,device_type:kinds[cfg.type],addr_offset:cfg.offset}
  }
  const key = "custom-" + entry.id
  run(`INSERT INTO t_point_template VALUES (?,?,?,?,?,?,NULL)
    ON CONFLICT (catalog_revision,template_id) DO UPDATE SET
      point_count=excluded.point_count,slot_mapping_json=excluded.slot_mapping_json`,
    key,base.template_name + " · " + r.cabinet,Object.keys(map).length,base.mold_code,stringify(map),version)
  return key
}

function writeRecord(run, entry, old) {
  const {id,position,revision} = entry
  const {project,room,cabinet,name,cabinet_type,comm_addr,catalog_revision,mode,base,
    operator,stage,pass,config,points,photos,events,pairedAt,installed,finish,...rest} = data(entry.row)
  const {id:collector, raw:collectorCode, ...gateway} = points[0]
  run("INSERT OR REPLACE INTO local_record VALUES (?,?,?,?,?,?,?,?,?)",
    id,position,mode,json(config),stage,pass,json(photos),stringify(gateway),extra(rest))
  const pointKey = stringify([points,photos,operator,pairedAt])
  if (pointKey !== old?.pointKey) {
    if (old?.locked) run("DELETE FROM t_pairing_point WHERE cabinet_id=?",id)
    for (let i=1; i<points.length; i++) {
      const {slot,name,phase,id:device,actual,addr,warn,alarm,mode:verify,
        note,physical,pass,raw,manual,amb,type,...fields} = points[i]
      run("INSERT INTO t_pairing_point VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        id+"/"+slot,id,slot,name,phase,device,kinds[actual],addr,warn,alarm,verify,photos[pass ?? 0],
        operator,pairedAt,note,physical,pass,raw,i,manual,amb,type,extra(fields))
    }
  }
  entry.pointKey = pointKey
  const previous = old?.eventKeys ?? []
  entry.eventKeys = events.map(e=>stringify(e))
  if (previous.length > events.length)
    run("DELETE FROM t_operation_log WHERE cabinet_id=? AND seq>=?",id,events.length)
  events.forEach(({at,action,...rest},i) => {
    if (previous[i] !== entry.eventKeys[i] || operator !== old?.operator)
      run("INSERT OR REPLACE INTO t_operation_log VALUES (?,?,?,?,?,?,?)",id+"/"+i,id,operator,action,at,i,extra(rest))
  })
  run("INSERT OR REPLACE INTO local_outbox VALUES (?,?,?)", pairingEventId(id,revision),id,revision)
}

export function applyFrame(run, next, before, current, catalog, syncRoom) {
  for (const room of next.rooms.values()) {
    const prior = before?.rooms.get(room.key)
    if (!prior) run(`INSERT INTO t_project_room
      (room_id,project_id,project_name,room_name,voltage_level) VALUES (?,?,?,?,?)`,
      room.id,room.projectId,room.project,room.name,room.voltage)
    else if (room.voltage !== prior.voltage)
      run("UPDATE t_project_room SET voltage_level=? WHERE room_id=?",room.voltage,room.id)
  }
  for (const e of next.cabinets.values()) {
    const r = e.row, old = before?.cabinets.get(e.key)
    const action = pairingCore().external_storage_callerThread_x_int_function_result_selectCabinet_x(
      old?.sig === e.sig,old?.role === e.role,old?.room.voltage === e.room.voltage,
      e.locked,old?.position !== e.position,r.installed === r.points?.length-1)
    if (action < 2) {
      if (action === 1)
        run("UPDATE local_record SET sort_index=? WHERE cabinet_id=?",e.position,e.id)
      e.pointKey = old.pointKey
      e.eventKeys = old.eventKeys
      continue
    }
    const version = r.catalog_revision ?? current
    const templateId = template(run, e, version, catalog)
    const gateway = e.locked ? r.points[0] : null
    const status = action === 3 ? "installed" : e.role
    if (e.locked) e.revision++
    run(`INSERT INTO t_cabinet VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)
      ON CONFLICT (cabinet_id) DO UPDATE SET cabinet_name=excluded.cabinet_name,
      cabinet_type=excluded.cabinet_type,template_id=excluded.template_id,collector_id=excluded.collector_id,
      comm_addr=excluded.comm_addr,status=excluded.status,catalog_revision=excluded.catalog_revision,
      revision=excluded.revision,installed=excluded.installed,finish_photo_url=excluded.finish_photo_url,
      collector_raw_code=excluded.collector_raw_code,operator=excluded.operator,
      paired_at=excluded.paired_at,base_addr=excluded.base_addr`,
      e.id,e.room.id,r.cabinet,r.name,r.cabinet_type,templateId,gateway?.id,r.comm_addr,
      status,version,e.revision,r.installed,r.finish,gateway?.raw,r.operator,r.pairedAt,r.base)
    if (e.locked) {
      writeRecord(run,e,old)
      if (e.room.sync !== "pending") {
        run("UPDATE t_project_room SET sync_status='pending' WHERE room_id=?",e.room.id)
        e.room.sync = "pending"
      }
    } else if (old?.locked) {
      for (const table of ["local_record","t_pairing_point","t_operation_log","local_outbox"])
        run("DELETE FROM " + table + " WHERE cabinet_id=?",e.id)
    }
  }
  for (const [key,item] of next.work) {
    const old = before?.work.get(key)
    if (item.sig !== old?.sig || item.voltage !== old?.voltage)
      run("INSERT OR REPLACE INTO local_work VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",...workValues(item))
  }
  if (before) {
    for (const [key,item] of before.work) if (!next.work.has(key))
      run("DELETE FROM local_work WHERE section=? AND position=?",item.section,item.position)
    const removed = new Set()
    for (const [key,e] of before.cabinets) {
      const current = next.cabinets.get(key)
      if (!current) run("DELETE FROM t_cabinet WHERE cabinet_id=?",e.id)
      if (e.locked && !current?.locked) removed.add(e.room.key)
    }
    for (const key of removed) {
      const room = next.rooms.get(key)
      if (room) room.sync = syncRoom(run,room.id)
    }
    for (const [key,r] of before.rooms) if (!next.rooms.has(key))
      run("DELETE FROM t_project_room WHERE room_id=?",r.id)
  }
  if (next.sessionKey !== before?.sessionKey)
    run("INSERT OR REPLACE INTO local_session VALUES (1,?,?,?)",...next.sessionValues)
}

function present(values) {
  for (const k of Object.keys(values)) if (values[k] == null) delete values[k]
  return values
}

function identity(row) {
  return {project_id:row.project_id, room_id:row.room_id, cabinet_id:row.cabinet_id,
    project:row.project_name, room:row.room_name, cabinet:row.cabinet_no ?? "",
    name:row.cabinet_name ?? "", sync_status:row.sync_status,
    voltage_level:row.voltage_level ?? "", cabinet_type:row.cabinet_type ?? "", comm_addr:row.comm_addr ?? ""}
}

export function readState(db) {
  const [s] = rows(db,"SELECT * FROM local_session")
  const state = {...s.extra_json, ...present({intent:s.intent_json,selected:s.selected}), records:[],paused:[],queue:[]}
  const locked = new Map()
  for (const r of rows(db,`SELECT c.*,p.project_id,p.project_name,p.room_name,p.voltage_level,p.sync_status,l.*
    FROM local_record l JOIN t_cabinet c USING(cabinet_id) JOIN t_project_room p USING(room_id)
    ORDER BY l.sort_index DESC`)) {
    const gw = {...r.collector_json,...present({id:r.collector_id,raw:r.collector_raw_code})}
    const row = {...r.extra_json,...identity(r), mode:r.mode,base:r.base_addr,config:r.config_json,
      stage:r.stage,pass:r.pass,operator:r.operator,pairedAt:r.paired_at,installed:r.installed,
      catalog_revision:r.catalog_revision,revision:r.revision,points:[gw],photos:r.photos_json,events:[]}
    if (r.finish_photo_url != null) row.finish = r.finish_photo_url
    locked.set(r.cabinet_id,row)
    state.records.push(row)
  }
  for (const p of rows(db,"SELECT * FROM t_pairing_point ORDER BY cabinet_id,slot_order")) {
    locked.get(p.cabinet_id).points.push({...p.extra_json,...present({
      slot:p.slot_code,name:p.point_name,phase:p.phase,id:p.device_id,actual:p.device_type == null ? null : kinds.indexOf(p.device_type),
      addr:p.reg_addr,warn:p.warn_temp,alarm:p.alarm_temp,mode:p.verify_mode,note:p.note,
      physical:p.physical_slot,pass:p.pass_index,raw:p.raw_code,manual:p.manual,amb:p.ambiguous,type:p.type_label
    })})
  }
  for (const e of rows(db,"SELECT * FROM t_operation_log ORDER BY cabinet_id,seq")) {
    locked.get(e.cabinet_id).events.push({...e.extra_json,at:e.operated_at,action:e.action})
  }
  for (const w of rows(db,`SELECT w.*,p.project_id,p.project_name,p.room_name,p.sync_status,c.cabinet_no,c.revision
    FROM local_work w JOIN t_project_room p USING(room_id) LEFT JOIN t_cabinet c USING(cabinet_id)
    ORDER BY w.section,w.position`)) {
    const row = {...w.extra_json,...identity(w),...present({catalog_revision:w.catalog_revision,revision:w.revision,
      mode:w.mode,base:w.base_addr,operator:w.operator,stage:w.stage,pass:w.pass,config:w.config_json,
      points:w.scans_json,photos:w.photos_json,events:w.events_json})}
    if (w.section === "draft") state.draft = row
    else state[w.section].push(row)
  }
  return state
}
