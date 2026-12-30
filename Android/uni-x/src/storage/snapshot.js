import {fields, rows} from "./schema.js"

function installation(records,photo){
  for(const row of records){
    row.install_photo_status=row[photo]?"captured":row.extra_json?.unavailable?"unavailable":"unrecorded"
    const extra=row.extra_json
    if(extra?.receiver)row.receiver=extra.receiver
    if(extra?.face)Object.assign(row,{cabinet_no:extra.cabinet,part:extra.part,spec:extra.spec,position:extra.position,face:extra.face,installed:extra.installed,skipped:extra.skipped})
    delete row.extra_json
  }
  return records
}

// All external formats read the same committed rows, including the capture-time settings.
export function snapshot(db, cabinetIds) {
  const params = cabinetIds == null ? [] : [JSON.stringify(cabinetIds)]
  const filter = cabinetIds == null ? "" :
    " WHERE cabinet_id IN (SELECT value FROM json_each(?)) AND status IN ('paired','installed')"
  const cabinets = "SELECT * FROM t_cabinet" + filter
  const query = (sql, condition, order = "") =>
    rows(db, sql + (filter ? " WHERE " + condition : "") + order, params)
  const byCabinet = "cabinet_id IN (SELECT cabinet_id FROM (" + cabinets + "))"
  const byTemplate = "(catalog_revision,template_id) IN (SELECT catalog_revision,template_id FROM (" + cabinets + "))"
  return {
    t_project_room: query("SELECT * FROM t_project_room", "room_id IN (SELECT room_id FROM (" + cabinets + "))"),
    t_cabinet: installation(rows(db,`SELECT t_cabinet.*,local_record.extra_json FROM t_cabinet
      LEFT JOIN local_record USING(cabinet_id)`+filter,params),"finish_photo_url"),
    t_mold_spec: query("SELECT " + fields.t_mold_spec + ",catalog_revision FROM t_mold_spec",
      "(catalog_revision,mold_code) IN (SELECT catalog_revision,mold_code FROM t_point_template WHERE " + byTemplate + ")"),
    t_point_template: query("SELECT " + fields.t_point_template + ",catalog_revision FROM t_point_template",byTemplate),
    t_qr_rule: query("SELECT " + fields.t_qr_rule + ",catalog_revision FROM t_qr_rule",
      "catalog_revision IN (SELECT catalog_revision FROM (" + cabinets + "))"," ORDER BY catalog_revision,priority DESC,rowid"),
    t_pairing_point: installation(query(`SELECT record_id,cabinet_id,slot_code,point_name,phase,device_id,device_type,
      reg_addr,warn_temp,alarm_temp,verify_mode,raw_photo_url,operator,paired_at,
      note,physical_slot,pass_index,raw_code,slot_order,
      json_extract(extra_json,'$.installPhoto') AS install_photo_url,extra_json FROM t_pairing_point`,byCabinet,
      " ORDER BY cabinet_id,slot_order"),"install_photo_url"),
    t_operation_log: query("SELECT log_id,cabinet_id,operator,action,operated_at FROM t_operation_log",
      byCabinet," ORDER BY cabinet_id,seq")
  }
}
