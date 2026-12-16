export const schemaVersion = "1.0"

const text = value => typeof value === "string"
const object = value => value !== null && typeof value === "object" && !Array.isArray(value)
const nonempty = value => text(value) && value.trim() !== ""

// V2 passes the extension verbatim plus its printed cabinet number.
// Site adapters may add project and room to disambiguate that number.
export function readCabinet(payload,marker) {
  if(marker?.version===2)return {cabinet:marker.cabinet}
  return nonempty(payload) ? {cabinet:payload.trim()} : null
}
const entries = (obj, test) => object(obj) && Object.values(obj).every(test)
const xy = p => object(p) && Number.isFinite(p.x) && Number.isFinite(p.y)
const area = p => xy(p) && Number.isFinite(p.width) && Number.isFinite(p.height)
const corners = obj => object(obj) && ["TL","TR","BR","BL"].every(k => xy(obj[k]) && nonempty(obj[k].tag))
const point = p => object(p) && nonempty(p.phase) && nonempty(p.point_name) && nonempty(p.device_type) && Number.isSafeInteger(p.addr_offset)
const typeMap = obj => object(obj) && (obj.parser === undefined || text(obj.parser)) &&
  ["codes","prefixes"].every(k => obj[k] === undefined || entries(obj[k], nonempty))
const index = value => value === null || Number.isSafeInteger(value)

// First column is the logical key within one imported revision.
const definitions = {
  t_mold_spec: {
    mold_code: text, rows: Number.isSafeInteger, cols: Number.isSafeInteger,
    width_mm: Number.isFinite, height_mm: Number.isFinite,
    slot_roi_json: value => entries(value, area) && !!value.GW, corner_tags_json: corners
  },
  t_point_template: {
    template_id: text, template_name: nonempty, point_count: Number.isSafeInteger,
    mold_code: nonempty, slot_mapping_json: value => entries(value,point)
  },
  t_qr_rule: {
    rule_id: text, vendor_name: nonempty, regex_pattern: nonempty, id_group: index, type_group: index,
    type_map_json: typeMap, priority: Number.isSafeInteger
  }
}
const tables = Object.keys(definitions)

export function readCatalog(input) {
  let bundle
  try { bundle = JSON.parse(input.replace(/^\uFEFF/, "")) }
  catch { return null }
  if (!object(bundle) || bundle.schema_version !== schemaVersion ||
      Object.keys(bundle).some(key => key !== "schema_version" && !tables.includes(key))) return null
  return normalizeCatalog(bundle)
}

export function normalizeCatalog(bundle) {
  const catalog = {}
  let count = 0
  for (const table of tables) {
    const rows = bundle[table] === undefined ? [] : bundle[table]
    if (!Array.isArray(rows)) return null
    const columns = Object.entries(definitions[table])
    const key = columns[0][0]
    const ids = new Set()
    catalog[table] = []
    for (const row of rows) {
      if (!object(row) || !columns.every(([field, valid]) => valid(row[field]))) return null
      const id = row[key]
      if (!id.trim() || ids.has(id)) return null
      ids.add(id)
      catalog[table].push(Object.fromEntries(columns.map(([field]) => [field, row[field]])))
    }
    count += rows.length
  }
  return count ? catalog : null
}
