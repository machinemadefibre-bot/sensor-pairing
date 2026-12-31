import {pairingCore} from "../domain/pairing.js"
import {database} from "../platform/database.js"
import {withBuffer} from "../platform/data.js"
import {previewCatalog, standardLayout} from "../domain/catalog.js"
import {rebaseShots} from "../domain/recovery.js"
import {applicationId, schemaVersion, schema, scalar, rows, transaction, configuration, saveConfiguration} from "./schema.js"
import {frame, attach, applyFrame, readState} from "./projection.js"
import {snapshot} from "./snapshot.js"

function pageDelta(C, previous, image, encode) {
  const offset = previous.length + C.storage_get_imageOffset_byte(image.length)
  return withBuffer(C,offset+image.length,(ptr,bytes) => {
    bytes.set(previous)
    bytes.set(image,offset)
    const length = C.storage_encode_pageDelta_byte(ptr,previous.length,image.length) >>> 0
    if (!length) throw Error("台账保存失败")
    return encode(bytes.subarray(previous.length,previous.length+length))
  })
}

function checkState(state) {
  const C = pairingCore()
  if (!C.storage_validate_ledger(
    Array.isArray(state.records),Array.isArray(state.queue),Array.isArray(state.paused),!!state.draft))
    throw Error("台账结构不完整")
  for (const group of [[state.draft],state.paused,state.records]) for (const r of group) {
    if (!C.storage_validate_cabinet(
      typeof r.project === "string",typeof r.room === "string",typeof r.cabinet === "string",
      Array.isArray(r.points),Array.isArray(r.events),Array.isArray(r.photos),r.mode != null))
      throw Error("柜体数据不完整")
  }
}

function originalFieldsEqual(a,b) {
  if (a === b) return true
  if (!a || !b || typeof a !== "object" || typeof b !== "object") return false
  if (Array.isArray(a) && (!Array.isArray(b) || a.length !== b.length)) return false
  return Object.keys(a).every(key => originalFieldsEqual(a[key],b[key]))
}

function openImage(SQL, bytes) {
  const db = new SQL.Database(bytes)
  try {
    db.run("PRAGMA foreign_keys=ON")
    return db
  } catch (error) {
    db.close()
    throw error
  }
}

export async function openStore(host, initialState, seed, {sqlite,encode,decode} = database) {
  const SQL = await sqlite()
  const C = pairingCore()
  const policy = C.storage_select_commit
  const source = host.readDatabase()
  if (source == null) throw Error("台账读取失败")
  let bytes = source === "" ? undefined : decode(source)
  let db = openImage(SQL, bytes)
  let version, state, last
  const revision = () => version
  const catalog = (v = version) => configuration(db,v)
  function reload() {
    state = readState(db)
    checkState(state)
    last = frame(state, null, true)
    return state
  }

  // COMMIT first produces a valid SQLite image. Publish it only if the database
  // bridge has replaced the previous file. Both SQL and I/O failures restore the old image.
  function commit(operation) {
    let changed = false
    try {
      transaction(db, run => operation((sql,...args) => {
        changed = true
        run(sql,...args)
      }))
      const action = policy(false,changed,!!bytes,!!host.writeDatabasePages)
      if (action) {
        const image = db.export()
        const saved = action === 2
          ? host.writeDatabasePages(pageDelta(C,bytes,image,encode))
          : host.writeDatabase(encode(image))
        if (!saved) throw Error("台账保存失败")
        bytes = image
      }
      return true
    } catch (error) {
      db.close()
      db = null
      if (policy(true,changed,!!bytes,false) === -2) throw error
      db = openImage(SQL, bytes)
      reload()
      return false
    }
  }

  function syncRoom(run,roomId) {
    const [{status}] = rows(db,`SELECT CASE
      WHEN EXISTS (SELECT 1 FROM local_outbox JOIN t_cabinet USING(cabinet_id) WHERE room_id=?) THEN 'pending'
      WHEN EXISTS (SELECT 1 FROM local_record JOIN t_cabinet USING(cabinet_id) WHERE room_id=?) THEN 'synced'
      ELSE 'local' END AS status`,[roomId,roomId])
    run("UPDATE t_project_room SET sync_status=? WHERE room_id=?",status,roomId)
    return status
  }
  function write(run,next) {
    const configs = new Map()
    applyFrame(run,next,last,version,v => {
      if (!configs.has(v)) configs.set(v,catalog(v))
      return configs.get(v)
    },syncRoom)
  }

  // Append new editions only for nonstandard live settings. Older signed
  // cabinets retain their exact revision, including its original geometry.
  function alignLayouts() {
    const drafts = [state.draft,...state.paused]
    const history = new Set(drafts.map(d=>d.catalog_revision).filter(v=>v!=null && v!==version))
    const editions = new Map()
    for (const v of [...history,version]) {
      const data = catalog(v), normalized = standardLayout(data,seed.t_mold_spec[0])
      // The last edition is the active configuration after reopening.
      if ((v===version && editions.size) || !originalFieldsEqual(data,normalized) || !originalFieldsEqual(normalized,data))
        editions.set(v,normalized)
    }
    if (!editions.size) return
    let next = version
    const ok = commit(run=>{
      const revisions = new Map()
      for (const [v,data] of editions) {
        saveConfiguration(run,++next,data)
        revisions.set(v,next)
      }
      for (const d of drafts)
        if (revisions.has(d.catalog_revision)) d.catalog_revision = revisions.get(d.catalog_revision)
      rebaseShots(state,revisions)
      write(run,frame(state,last))
    })
    if (!ok) throw Error("托盘配置更新失败")
    version = next
    reload()
  }

  try {
    if (bytes !== undefined) {
      if (!C.storage_validate_image(
        scalar(db,"PRAGMA application_id") === applicationId, scalar(db,"PRAGMA user_version") === schemaVersion,
        scalar(db,"PRAGMA integrity_check") === "ok", !db.exec("PRAGMA foreign_key_check").length))
        throw Error("台账损坏或数据库版本不兼容")
      version = scalar(db,"SELECT max(catalog_revision) FROM t_catalog_revision")
    } else {
      checkState(initialState)
      version = 1
      db.run(schema)
      commit(run => {
        saveConfiguration(run,version,seed)
        write(run,frame(initialState))
      })
    }
    reload()
    alignLayouts()
  } catch (error) {
    db?.close()
    throw error
  }

  function save(value) {
    let next
    const ok = commit(run => {
      checkState(value)
      next = frame(value,last)
      write(run,next)
    })
    if (ok) {
      attach(next)
      state = value
      last = next
    }
    return ok
  }
  function saveCatalog(patch) {
    if (!commit(run => {
      const {data} = previewCatalog(catalog(),patch)
      saveConfiguration(run,version+1,data)
    })) return false
    version++
    return true
  }
  function roomCabinets(project_id,room_id) {
    return rows(db,`SELECT c.cabinet_id,c.cabinet_no,c.cabinet_name FROM t_project_room p JOIN t_cabinet c USING(room_id)
      JOIN local_record l USING(cabinet_id)
      WHERE p.project_id=? AND p.room_id=? AND c.status IN ('paired','installed')
      ORDER BY l.sort_index`,[project_id,room_id])
  }
  const gatewaySource = ` FROM local_record l JOIN t_cabinet c USING(cabinet_id)
    JOIN t_project_room r USING(room_id)
    LEFT JOIN t_point_template t USING(catalog_revision,template_id)
    WHERE r.project_id=? AND c.status IN ('paired','installed') AND c.collector_id<>''`
  function gatewayReceivers(projectId) {
    return rows(db,"SELECT c.collector_id" + gatewaySource +
      " GROUP BY c.collector_id ORDER BY max(l.sort_index) DESC",[projectId]).map(row => row.collector_id).filter(id => id.trim())
  }
  function gatewayPoints(projectId,ids) {
    // Validate each signed record before merging receivers. Empty tray cells are not points.
    return rows(db,`SELECT c.collector_id,coalesce(t.point_count,json_array_length(l.extra_json,'$.layout')) AS expected,
      (SELECT json_group_array(device_id ORDER BY slot_order) FROM t_pairing_point
        WHERE cabinet_id=c.cabinet_id) AS sensors_json` + gatewaySource +
      " AND c.collector_id IN (SELECT value FROM json_each(?)) ORDER BY l.sort_index DESC",
      [projectId,JSON.stringify(ids)])
  }
  function pending() {
    return rows(db,"SELECT event_id,cabinet_id,revision FROM local_outbox ORDER BY rowid")
  }
  function ack(eventId) {
    const [event] = rows(db,`SELECT c.room_id FROM local_outbox q JOIN t_cabinet c USING(cabinet_id)
      WHERE q.event_id=? AND q.revision=c.revision`,[eventId])
    if (!event) return false
    let status
    const ok = commit(run => {
      run("DELETE FROM local_outbox WHERE event_id=?",eventId)
      status = syncRoom(run,event.room_id)
    })
    if (ok) {
      for (const r of last.rooms.values()) if (r.id === event.room_id) r.sync = status
      attach(last)
    }
    return ok
  }
  return {get state(){return state}, save,reload,revision,catalog,saveCatalog,roomCabinets,gatewayReceivers,gatewayPoints,pending,ack,
    snapshot: ids => snapshot(db,ids), close: () => db.close()}
}
