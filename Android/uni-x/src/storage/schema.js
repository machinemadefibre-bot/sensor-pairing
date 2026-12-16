export const applicationId = 0x57545052
export const schemaVersion = 1

// catalog_revision links the settings used during capture, including older editions.
export const schema = `
PRAGMA application_id=${applicationId};
PRAGMA user_version=${schemaVersion};
CREATE TABLE t_catalog_revision (
  catalog_revision INTEGER PRIMARY KEY, created_at TEXT NOT NULL
);
CREATE TABLE t_mold_spec (
  mold_code TEXT NOT NULL, rows INTEGER NOT NULL, cols INTEGER NOT NULL,
  width_mm REAL NOT NULL, height_mm REAL NOT NULL,
  slot_roi_json TEXT NOT NULL, corner_tags_json TEXT NOT NULL,
  catalog_revision INTEGER NOT NULL REFERENCES t_catalog_revision,
  PRIMARY KEY (catalog_revision, mold_code)
);
CREATE TABLE t_point_template (
  template_id TEXT NOT NULL, template_name TEXT NOT NULL, point_count INTEGER NOT NULL,
  mold_code TEXT NOT NULL, slot_mapping_json TEXT NOT NULL, catalog_revision INTEGER NOT NULL,
  mode INTEGER,
  PRIMARY KEY (catalog_revision, template_id), UNIQUE (catalog_revision, mode),
  FOREIGN KEY (catalog_revision, mold_code) REFERENCES t_mold_spec
);
CREATE TABLE t_qr_rule (
  rule_id TEXT NOT NULL, vendor_name TEXT NOT NULL, regex_pattern TEXT NOT NULL,
  id_group INTEGER, type_group INTEGER, type_map_json TEXT NOT NULL, priority INTEGER NOT NULL,
  catalog_revision INTEGER NOT NULL REFERENCES t_catalog_revision,
  PRIMARY KEY (catalog_revision, rule_id)
);
CREATE TABLE t_project_room (
  room_id TEXT PRIMARY KEY NOT NULL, project_id TEXT NOT NULL,
  project_name TEXT NOT NULL, room_name TEXT NOT NULL, voltage_level TEXT,
  sync_status TEXT NOT NULL DEFAULT 'local', UNIQUE (project_name, room_name)
);
CREATE TABLE t_cabinet (
  cabinet_id TEXT PRIMARY KEY NOT NULL, room_id TEXT NOT NULL REFERENCES t_project_room,
  cabinet_no TEXT NOT NULL, cabinet_name TEXT, cabinet_type TEXT,
  template_id TEXT, collector_id TEXT, comm_addr TEXT, status TEXT NOT NULL,
  catalog_revision INTEGER NOT NULL REFERENCES t_catalog_revision,
  revision INTEGER NOT NULL DEFAULT 0, installed INTEGER, finish_photo_url TEXT,
  collector_raw_code TEXT, operator TEXT, paired_at TEXT, base_addr INTEGER,
  UNIQUE (room_id, cabinet_no),
  FOREIGN KEY (catalog_revision, template_id) REFERENCES t_point_template
);
CREATE TABLE t_pairing_point (
  record_id TEXT PRIMARY KEY NOT NULL, cabinet_id TEXT NOT NULL REFERENCES t_cabinet ON DELETE CASCADE,
  slot_code TEXT NOT NULL, point_name TEXT, phase TEXT, device_id TEXT, device_type TEXT,
  reg_addr INTEGER, warn_temp REAL, alarm_temp REAL, verify_mode TEXT,
  raw_photo_url TEXT, operator TEXT, paired_at TEXT,
  note TEXT, physical_slot TEXT, pass_index INTEGER, raw_code TEXT,
  slot_order INTEGER NOT NULL, manual INTEGER, ambiguous INTEGER, type_label TEXT, extra_json TEXT,
  UNIQUE (cabinet_id, slot_order), UNIQUE (cabinet_id, slot_code)
);
CREATE TABLE t_operation_log (
  log_id TEXT PRIMARY KEY NOT NULL, cabinet_id TEXT NOT NULL REFERENCES t_cabinet ON DELETE CASCADE,
  operator TEXT, action TEXT NOT NULL, operated_at TEXT NOT NULL, seq INTEGER NOT NULL,
  extra_json TEXT, UNIQUE (cabinet_id, seq)
);
CREATE TABLE local_outbox (
  event_id TEXT PRIMARY KEY NOT NULL, cabinet_id TEXT UNIQUE NOT NULL REFERENCES t_cabinet ON DELETE CASCADE,
  revision INTEGER NOT NULL
);
CREATE TABLE local_record (
  cabinet_id TEXT PRIMARY KEY NOT NULL REFERENCES t_cabinet ON DELETE CASCADE,
  sort_index INTEGER NOT NULL, mode INTEGER NOT NULL, config_json TEXT NOT NULL,
  stage TEXT, pass INTEGER, photos_json TEXT NOT NULL, collector_json TEXT NOT NULL, extra_json TEXT
);
-- Unconfirmed scans retain their sparse slot indexes, including empty and disabled slots.
-- A queued item, a working copy and a signed-off record may refer to the same cabinet.
CREATE TABLE local_work (
  section TEXT NOT NULL, position INTEGER NOT NULL, room_id TEXT NOT NULL REFERENCES t_project_room,
  cabinet_id TEXT REFERENCES t_cabinet, cabinet_name TEXT, cabinet_type TEXT, comm_addr TEXT,
  voltage_level TEXT, catalog_revision INTEGER REFERENCES t_catalog_revision,
  mode INTEGER, base_addr INTEGER, operator TEXT, stage TEXT, pass INTEGER,
  config_json TEXT, scans_json TEXT, photos_json TEXT, events_json TEXT, extra_json TEXT,
  PRIMARY KEY (section, position)
);
CREATE TABLE local_session (
  id INTEGER PRIMARY KEY, intent_json TEXT, selected INTEGER, extra_json TEXT
);
`

export const fields = {
  t_mold_spec: "mold_code,rows,cols,width_mm,height_mm,slot_roi_json,corner_tags_json",
  t_point_template: "template_id,template_name,point_count,mold_code,slot_mapping_json",
  t_qr_rule: "rule_id,vendor_name,regex_pattern,id_group,type_group,type_map_json,priority"
}

export function rows(db, sql, params = []) {
  const result = db.exec(sql, params)[0]
  if (!result) return []
  const {columns, values} = result
  const json = columns.map(k => k.endsWith("_json"))
  return values.map(values => {
    const row = {}
    for (let i = 0; i < columns.length; i++) {
      const value = values[i]
      row[columns[i]] = json[i] && value != null ? JSON.parse(value) : value
    }
    return row
  })
}

export function scalar(db, sql) {
  return db.exec(sql)[0].values[0][0]
}

// Parameterized statements live for one transaction. sql.js may reopen its file at export.
export function transaction(db, write) {
  const cache = new Map()
  function run(sql, ...params) {
    let stmt = cache.get(sql)
    if (!stmt) {
      stmt = db.prepare(sql)
      cache.set(sql, stmt)
    }
    stmt.run(params.map(x => x ?? null))
  }
  db.run("BEGIN")
  try {
    write(run)
  } finally {
    for (const stmt of cache.values()) stmt.free()
  }
  db.run("COMMIT")
}

export function saveConfiguration(run, revision, data) {
  run("INSERT INTO t_catalog_revision VALUES (?,?)", revision, new Date().toISOString())
  for (const [table, columns] of Object.entries(fields)) {
    const names = columns.split(",")
    const template = table === "t_point_template"
    const insert = "INSERT INTO " + table + " (" + columns + ",catalog_revision" +
      (template ? ",mode" : "") + ") VALUES (" + names.map(() => "?").join(",") +
      (template ? ",?,?)" : ",?)")
    let mode = 0
    for (const row of data[table]) {
      const values = names.map(k => k.endsWith("_json") ? JSON.stringify(row[k]) : row[k])
      values.push(revision)
      if (template) values.push(mode++)
      run(insert, ...values)
    }
  }
}

export function configuration(db, revision) {
  const result = {}
  for (const [table, columns] of Object.entries(fields)) {
    const order = table === "t_qr_rule" ? " ORDER BY priority DESC,rowid" :
      table === "t_point_template" ? " AND mode IS NOT NULL ORDER BY mode" : " ORDER BY rowid"
    result[table] = rows(db, "SELECT " + columns + " FROM " + table + " WHERE catalog_revision=?" + order, [revision])
  }
  return result
}
