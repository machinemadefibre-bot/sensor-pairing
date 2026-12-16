import {previewCatalog, standardLayout} from "../domain/catalog.js"
import {rebaseShots} from "../domain/recovery.js"
import {applicationId, schemaVersion, schema, scalar, rows, transaction, configuration, saveConfiguration} from "./schema.js"
import {frame, attach, applyFrame, readState} from "./projection.js"
import {snapshot} from "./snapshot.js"

async function sqlite() {
  if (!globalThis.initSqlJs) {
    await new Promise((resolve,reject) => {
      const script = document.createElement("script")
      script.src = "/static/sql-wasm.js"
      script.onload = resolve
      script.onerror = reject
      document.head.appendChild(script)
    })
  }
  return globalThis.initSqlJs({locateFile: file => "/static/" + file, useOldExtensionFunctions:false})
}

function decode(text) {
  if (Uint8Array.fromBase64) return Uint8Array.fromBase64(text)
  const s = atob(text), bytes = new Uint8Array(s.length)
  for (let i = 0; i < s.length; i++) bytes[i] = s.charCodeAt(i)
  return bytes
}

function encode(bytes) {
  if (bytes.toBase64) return bytes.toBase64()
  const parts = []
  for (let i = 0; i < bytes.length; i += 24576)
    parts.push(btoa(String.fromCharCode.apply(null,bytes.subarray(i,i+24576))))
  return parts.join("")
}

// Same CRC-32 as java.util.zip.CRC32. Also checked against zlib in the host simulation.
const crcTable = Uint32Array.from({length:256}, (_,i) => {
  for (let j=0; j<8; j++) i = (i >>> 1) ^ ((i & 1) ? 0xedb88320 : 0)
  return i
})
function crc32(bytes, length) {
  let value = -1
  for (let i=0; i<length; i++) value = (value >>> 8) ^ crcTable[(value ^ bytes[i]) & 255]
  return ~value
}

// WTP revision 1 header, sorted page records and a trailing CRC-32, all big-endian.
// The host additionally compares its entire last snapshot with the file on disk.
function pageDelta(previous, image) {
  const header = new DataView(image.buffer,image.byteOffset).getUint16(16)
  const n = header === 1 ? 65536 : header
  const stride = n/4
  const a = new Uint32Array(previous.buffer,previous.byteOffset,previous.length/4)
  const b = new Uint32Array(image.buffer,image.byteOffset,image.length/4)
  const pages = []
  for (let i=0; i<b.length; i+=stride) {
    for (let j=i; j<i+stride; j++) {
      if (b[j] !== a[j]) {
        pages.push(i/stride)
        break
      }
    }
  }
  const bytes = new Uint8Array(28 + pages.length*(4+n))
  const view = new DataView(bytes.buffer)
  view.setUint32(0,0x57545001)
  view.setUint32(4,previous.length)
  view.setUint32(8,crc32(previous,previous.length))
  view.setUint32(12,image.length)
  view.setUint32(16,n)
  view.setUint32(20,pages.length)
  let pos = 24
  for (const p of pages) {
    view.setUint32(pos,p)
    bytes.set(image.subarray(p*n,p*n+n),pos+4)
    pos += 4+n
  }
  view.setUint32(pos,crc32(bytes,pos))
  return bytes
}

function checkState(state) {
  if (!Array.isArray(state.records) || !Array.isArray(state.queue) || !Array.isArray(state.paused) || !state.draft)
    throw Error("台账结构不完整")
  for (const r of [state.draft,...state.paused,...state.records]) {
    if (typeof r.project !== "string" || typeof r.room !== "string" || typeof r.cabinet !== "string" ||
      !Array.isArray(r.points) || !Array.isArray(r.events) || !Array.isArray(r.photos) || r.mode == null)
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

export async function openStore(host, initialState, seed) {
  const SQL = await sqlite()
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
      if (changed) {
        const image = db.export()
        const saved = bytes && host.writeDatabasePages
          ? host.writeDatabasePages(encode(pageDelta(bytes,image)))
          : host.writeDatabase(encode(image))
        if (!saved) throw Error("台账保存失败")
        bytes = image
      }
      return true
    } catch (error) {
      db.close()
      db = null
      if (!bytes) throw error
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
      if (scalar(db,"PRAGMA application_id") !== applicationId || scalar(db,"PRAGMA user_version") !== schemaVersion ||
        scalar(db,"PRAGMA integrity_check") !== "ok" || db.exec("PRAGMA foreign_key_check").length)
        throw Error("台账损坏或数据库版本不兼容")
      version = scalar(db,"SELECT max(catalog_revision) FROM t_catalog_revision")
    } else {
      const text = host.read()
      if (text == null) throw Error("旧台账读取失败")
      const old = text === "" ? initialState : JSON.parse(text)
      if (old.paused === undefined) old.paused = []
      checkState(old)
      version = 1
      for (const r of [old.draft,...old.paused,...old.records]) if (r.photos.length) r.catalog_revision ??= version
      db.run(schema)
      commit(run => {
        saveConfiguration(run,version,seed)
        write(run,frame(old))
        if (text && !originalFieldsEqual(old,readState(db))) throw Error("旧台账迁移校验失败")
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
  return {get state(){return state}, save,reload,revision,catalog,saveCatalog,pending,ack,
    snapshot: ids => snapshot(db,ids), close: () => db.close()}
}
