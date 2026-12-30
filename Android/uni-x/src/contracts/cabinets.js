import {schemaVersion} from "./catalog.js"

const invalid = "柜体清单或测温点表格式不符"
const required = "请先选择项目和配电室"
const clean = value => typeof value === "string" && !/[\x00-\x08\x0b\x0c\x0e-\x1f\ufffd]/.test(value)
const names = ["柜号","柜名","配电室","柜型","通信地址","电压等级"]
const plan = ["项目名称","配电室","收发器编号","零件种类","柜号","柜内位置","相别"]
const points = ["序","柜号/柜名","槽位","监测点位","相别","传感器 ID","设备类型","绑定采集器","寄存器","预警/报警"]

// Delimiters inside quoted fields are data, including embedded line breaks.
function delimited(text) {
  const cells = /(?:"((?:[^"]|"")*)"|([^",\t\r\n]*))([,\t]|\r\n?|\n|$)/gy
  const rows = []
  let row = [], delimiter, line = 1
  while (cells.lastIndex < text.length) {
    const m = cells.exec(text)
    if (!m) return null
    row.push((m[1] === undefined ? m[2] : m[1].replace(/""/g,'"')).trim())
    if (m[3] === "," || m[3] === "\t") {
      if (delimiter && delimiter !== m[3]) return null
      delimiter = m[3]
    } else {
      row.rowNumber = line++
      if (row.some(Boolean)) rows.push(row)
      row = []
    }
  }
  if (row.length) {
    row.rowNumber = line
    row.push("")
    rows.push(row)
  }
  return rows
}

function workbook({shared,sheets}) {
  const tags = (node,name) => Array.from(node.getElementsByTagNameNS("*",name))
  const xml = (text,root) => {
    if (!text || text.includes("<!DOCTYPE")) return null
    const node = new DOMParser().parseFromString(text,"application/xml").documentElement
    return node.localName === root ? node : null
  }
  const value = node => tags(node,"t").map(t => t.textContent).join("")
  const strings = shared && xml(shared,"sst")
  if (shared && !strings) return null
  const pool = strings ? tags(strings,"si").map(value) : []
  const tables = []
  for (const sheet of sheets) {
    const root = xml(sheet,"worksheet")
    if (!root) return null
    const rows = []
    for (const row of tags(root,"row")) {
      const fields = []
      for (const cell of tags(row,"c")) {
        const ref = cell.getAttribute("r")
        let col = fields.length
        if (ref) {
          const match = /^([A-Z]+)\d+$/.exec(ref)
          if (!match) return null
          col = 0
          for (const c of match[1]) col = 26*col+c.charCodeAt(0)-64
          if (col > 16384) return null
          col--
        }
        const type = cell.getAttribute("t")
        const v = tags(cell,"v")[0]?.textContent ?? ""
        const field = type === "s" ? pool[v] : type === "inlineStr" ? value(cell) : v
        if (!clean(field)) return null
        fields[col] = field.trim()
      }
      if (fields.some(Boolean)) {
        fields.rowNumber = row.getAttribute("r")
        rows.push(fields)
      }
    }
    if (rows.length) tables.push(rows)
  }
  const info = tables.find(([h]) => h[0] === "项目名称" && !h.includes("收发器编号"))
  const measurements = tables.find(t => t !== info && t.some(h => h.includes("传感器种类") && h.includes("收发器编号")))
  if (measurements) {
    const start = measurements.findIndex(h => h.includes("收发器编号"))
    const rows = measurements.slice(start)
    rows.project = info?.[0][1] ?? ""
    return rows
  }
  return tables.find(([h]) => h.includes("收发器编号")) ||
         tables.find(([h]) => h.includes("柜号") && h.includes("配电室") && h.includes("柜名")) ||
         tables.find(([h]) => points.every((v,i) => h[i] === v))
}

const partNames = new Map([["螺母","螺帽"],["直垫片","垫片"]])
const sizedParts = new Set(["螺帽","垫片","L型垫片"])

function readPlan(table) {
  const [header,...rows] = table
  const sharedProject = table.project !== undefined
  if (sharedProject && !table.project) return {error:"请在基础信息中填写项目名称"}
  const fields = sharedProject ? ["配电室","收发器编号","传感器种类","柜号","柜内位置","相别"] : plan
  const columns = fields.map(name => header.indexOf(name))
  const specColumn = header.indexOf("规格")
  if (columns.some(i => i < 0 || header.lastIndexOf(header[i]) !== i)) return {error:invalid}
  const receivers = new Map()
  for (const [i,row] of rows.entries()) {
    const number = row.rowNumber || i+2
    const values = columns.map(c => row[c])
    if (sharedProject) values.unshift(table.project)
    if (!clean(values[2]) || !values[2].trim()) return {error:`第${number}行缺少收发器编号`}
    const missing = values.slice(0,-1).findIndex(v => !v || !clean(v))
    if (missing >= 0) return {error:`请检查第${number}行的${plan[missing]}`}
    const [project,room,receiver,kind,cabinet,position,label] = values
    const part = partNames.get(kind) ?? kind
    const spec = sizedParts.has(part) ? row[specColumn] ?? "" : ""
    if (!clean(spec)) return {error:`请检查第${number}行的规格`}
    let phase = ""
    if (part !== "柔性标签") {
      if (!label || !clean(label)) return {error:`请检查第${number}行的相别`}
      phase = label.toUpperCase().replace(/^([ABCN])相$/, "$1")
      if (!["A","B","C","N","环境温度"].includes(phase)) return {error:`第${number}行相别无法识别`}
    }
    const key = JSON.stringify([project,room,receiver])
    if (!receivers.has(key)) receivers.set(key,{
      project,room,receiver,cabinet:receiver,name:"",comm_addr:receiver,cabinet_type:"",voltage_level:"",layout:[]
    })
    receivers.get(key).layout.push({part,spec,cabinet,position,phase})
  }
  return receivers.size ? {cabinets:[...receivers.values()]} : {error:"点表中没有待配点位"}
}

function snapshot(data) {
  if (data.schema_version !== schemaVersion || !Array.isArray(data.t_cabinet) ||
      !Array.isArray(data.t_project_room)) return null
  const rooms = new Map()
  for (const r of data.t_project_room) {
    if (!r?.room_id || rooms.has(r.room_id)) return null
    rooms.set(r.room_id,r)
  }
  const rows = [["项目",...names]]
  const orders = [[...plan,"规格"]],receivers = new Map()
  for (const c of data.t_cabinet) {
    const room = rooms.get(c?.room_id)
    if (!room) return null
    if (c.receiver) {
      if (!c.cabinet_id || receivers.has(c.cabinet_id)) return null
      receivers.set(c.cabinet_id,[room.project_name,room.room_name,c.receiver])
      continue
    }
    rows.push([room.project_name,c.cabinet_no,c.cabinet_name ?? "",room.room_name,
      c.cabinet_type ?? "",c.comm_addr ?? "",room.voltage_level ?? ""])
  }
  if (receivers.size) {
    if (!Array.isArray(data.t_pairing_point)) return null
    for (const p of data.t_pairing_point) {
      const order = receivers.get(p?.cabinet_id)
      if (order) orders.push([...order,p.part,p.cabinet_no,p.position,p.phase,p.spec])
    }
    const result = readPlan(orders)
    if (result.cabinets?.length !== receivers.size) return null
    rows.orders = result.cabinets
  }
  return rows
}

export function readCabinets(input,current,directory) {
  let rows
  if (typeof input === "string") {
    const text = input.trim()
    if (!clean(text)) return {error:invalid}
    if (/^[{\[]/.test(text)) {
      let data
      try { data = JSON.parse(text) } catch { return {error:invalid} }
      if (!("t_cabinet" in data || "t_project_room" in data)) return {catalog:text}
      rows = snapshot(data)
    } else rows = delimited(text)
  } else if (Array.isArray(input?.sheets)) rows = workbook(input)
  if (!rows?.length) return {error:invalid}
  const header = rows[0]
  if (header.includes("收发器编号")) return readPlan(rows)
  const pointTable = points.every((name,i) => header[i] === name)
  const named = header.includes("柜号")
  if (named && !names.slice(0,3).every(name => header.includes(name))) return {error:invalid}
  const columns = names.map((name,i) => named ? header.indexOf(name) : i)
  const projectIndex = named ? header.indexOf("项目") : -1
  const cabinets = rows.orders ?? []
  const {project,room} = current
  const rooms = new Map()
  if (pointTable) {
    for (const c of directory) {
      if (c.project !== project) continue
      if (!rooms.has(c.cabinet)) rooms.set(c.cabinet,new Set())
      rooms.get(c.cabinet).add(c.room)
    }
    if (!project || !room || !current.cabinet && !rooms.size) return {error:required}
  }
  for (const row of rows.slice(named || pointTable ? 1 : 0)) {
    if (!row.every(clean)) return {error:invalid}
    if (pointTable) {
      if (row.length !== points.length || !row[1]) return {error:invalid}
      const [cabinet,...rest] = row[1].split(" ")
      const known = rooms.get(cabinet)
      const location = known?.size === 1 ? known.values().next().value :
        known ? (known.has(room) ? room : "") : room
      if (!location || !cabinet) return {error:"请使用含配电室的 Excel 工作簿"}
      cabinets.push({project,room:location,cabinet,name:rest.join(" "),cabinet_type:"",comm_addr:"",voltage_level:""})
    } else {
      if (!named && (row.length < 3 || row.length > names.length)) return {error:invalid}
      const [cabinet,name,location,cabinet_type,comm_addr,voltage_level] = columns.map(i => row[i] ?? "")
      const site = projectIndex < 0 ? project : row[projectIndex]
      if (!site?.trim() || !cabinet.trim() || !location.trim()) return {error:invalid}
      cabinets.push({project:site,room:location,cabinet,name,cabinet_type,comm_addr,voltage_level})
    }
  }
  return cabinets.length ? {cabinets} : {error:invalid}
}
