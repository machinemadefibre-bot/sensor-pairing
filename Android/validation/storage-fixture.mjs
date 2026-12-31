import {crc32} from "node:zlib"
// 在隔离的 SQLite 库中生成台账样本。照片只引用文件名。
export function fixture(count = 100) {
  const draft = {
    project: "城南站", room: "配电室 1", cabinet: "", name: "", mode: 5,
    operator: "王工", base: 40001, config: {}, points: [], photos: [], events: [],
    stage: "", pass: 0
  }
  const records = Array.from({length: count}, (_, index) => {
    const n = String(index + 1).padStart(4, "0")
    const pairedAt = new Date(Date.UTC(2026, 11, 15, 1, index)).toISOString()
    const room = "配电室 " + (1 + Math.floor(index / 20))
    const points = Array.from({length: 13}, (_, i) => {
      const row = Math.ceil(i / 3)
      const phase = i ? "ABC"[(i-1) % 3] : ""
      const slot = i ? phase + row : "GW"
      const actual = [5, 1, 1, 2, 3][row]
      const type = ["GW 采集器", "S1 触头", "S1 触头", "S2 电缆", "S3 母排"][row]
      const id = i ? "260A" + n + String(i).padStart(4, "0") : "2026" + n
      const name = i ? phase + "相" + ["", "上触头", "下触头", "电缆头", "母排"][row] : "采集器"
      const limits = i ? {warn: row > 2 ? 65 : 70, alarm: row > 2 ? 80 : 85} : {}
      return {raw: "YT|" + type.slice(0, 2) + "|" + id, manual: 0, amb: 0, id,
        actual, mode: "整盘", slot, physical: slot, pass: 0, name, type, phase,
        addr: i ? 40000 + i : null, ...limits}
    })
    return {...draft, room, cabinet: "AH" + n, name: n + " 进线柜", points, pairedAt,
      stage: "verify", installed: 0, photos: ["00000000-0000-0000-0000-00000000" + n + ".jpg"],
      events: [{at: pairedAt, action: "整盘"}, {at: pairedAt, action: "锁定"}]}
  })
  return {draft, records, paused: [], queue: []}
}

export function patched(old, encoded) {
  const delta = Buffer.from(encoded,"base64")
  const size = delta.readUInt32BE(12), n = delta.readUInt32BE(16)
  if (delta.readUInt32BE(0) !== 0x57545001 || delta.readUInt32BE(4) !== old.length ||
      delta.readUInt32BE(8) !== crc32(old) ||
      28 + (4+n)*delta.readUInt32BE(20) !== delta.length ||
      crc32(delta.subarray(0, -4)) !== delta.readUInt32BE(delta.length-4)) throw Error("corrupt page packet")
  const out = Buffer.alloc(size)
  old.copy(out)
  for (let i=24; i<delta.length-4; i+=4+n)
    delta.copy(out,delta.readUInt32BE(i)*n,i+4,i+4+n)
  return out
}

// Load the 12B samples through a cabinet ledger with their original template.
export async function cabinetLedger(cabinet = "", mode = 5) {
  await import("./bind.mjs")
  const {default:init} = await import("../uni-x/src/static/sql-wasm.js")
  const {default:seed} = await import("../uni-x/src/domain/defaults.json", {with:{type:"json"}})
  const {openStore} = await import("../uni-x/src/storage/index.js")
  await init({useOldExtensionFunctions:false})
  globalThis.initSqlJs = init
  const state = fixture(0)
  const scope = {project:"东厂区", room:"1号配电室", mode}
  Object.assign(state.draft,scope,{cabinet})
  state.queue = ["AH01","AH02"].map(cabinet => ({...scope,cabinet}))
  let image
  const store = await openStore({
    readDatabase:()=>"",
    writeDatabase:bytes=>{image=bytes;return true}
  },state,seed)
  store.close()
  return image
}
