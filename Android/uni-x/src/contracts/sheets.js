import {kinds, typeNames} from "../domain/catalog.js"

const labels = new Map(kinds.map((code, i) => [code, typeNames[i]]))
const templateKey = row => row.catalog_revision + ":" + row.template_id

export function pointRows(data) {
  const rows = [["序","柜号/柜名","槽位","监测点位","相别","传感器 ID","设备类型","绑定采集器","寄存器","预警/报警"]]
  const cabinets = new Map(data.t_cabinet.map(c => [c.cabinet_id,c]))
  for (const p of data.t_pairing_point) {
    const c = cabinets.get(p.cabinet_id)
    const label = [c.cabinet_no,c.cabinet_name].filter(Boolean).join(" ")
    const phase = /^[ABC]$/.test(p.phase) ? p.phase + "相" : p.phase
    const limits = p.warn_temp == null && p.alarm_temp == null
      ? "" : (p.warn_temp ?? "") + "/" + (p.alarm_temp ?? "") + "℃"
    rows.push([rows.length, label, p.slot_code, p.point_name, phase, p.device_id,
      labels.get(p.device_type) ?? p.device_type, c.collector_id ?? "", p.reg_addr, limits])
  }
  return rows
}

export function workbookRows(data) {
  const rooms = new Map(data.t_project_room.map(r => [r.room_id,r]))
  const templates = new Map(data.t_point_template.map(t => [templateKey(t),t.template_name]))
  const cabinets = [["项目","配电室","电压等级","柜号","柜名","柜型","采集器 ID","通信地址","首寄存器","模板","已装柜"]]
  const log = [["调试人","时间","项目","配电室","柜号","记录","槽位","核验方式","备注","原始码"]]
  const location = new Map()
  for (const c of data.t_cabinet) {
    const r = rooms.get(c.room_id)
    location.set(c.cabinet_id, [r.project_name,r.room_name,c.cabinet_no])
    cabinets.push([r.project_name,r.room_name,r.voltage_level,c.cabinet_no,c.cabinet_name,
      c.cabinet_type,c.collector_id,c.comm_addr,c.base_addr,templates.get(templateKey(c)),c.installed])
  }
  for (const e of data.t_operation_log) {
    log.push([e.operator, e.operated_at, ...location.get(e.cabinet_id), e.action,"","","",""])
  }
  for (const p of data.t_pairing_point) {
    if (p.note || p.verify_mode !== "整盘") {
      log.push([p.operator, p.paired_at, ...location.get(p.cabinet_id),
        "锁定点位", p.slot_code, p.verify_mode, p.note, p.raw_code])
    }
  }
  return [
    [data.t_cabinet.length === 1 ? "测温点表" : "整站汇总点表", pointRows(data)],
    ["柜体与采集器通信参数表", cabinets],
    ["调试人员、时间与异常核验日志", log]
  ]
}
