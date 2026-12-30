import fs from 'node:fs'
import path from 'node:path'
import {createHash} from 'node:crypto'
import {createReader} from '../../Android/uni-x/src/domain/scan.js'

const dir = process.argv[2]
const android = path.resolve(import.meta.dirname, '../../Android')
const json = file => JSON.parse(fs.readFileSync(file, 'utf8'))
const digest = bytes => createHash('sha256').update(bytes).digest('hex')
const src = path.join(android, 'uni-x/src')
const spec = json(path.join(src, 'domain/defaults.json')).t_mold_spec[0]
const names = Object.keys(spec.slot_roi_json)
const mold = {corners:Object.values(spec.corner_tags_json),roi:[null,...Object.values(spec.slot_roi_json)]}
const targets = names.map((_,i)=>({i:i+1,j:i+1}))
const wasm = fs.readFileSync(path.join(android, 'assets/pair-simd.wasm'))
async function scanSlots(module, core, mold, targets, readSlots) {
  const batch = []
  for (const target of targets) {
    const [hit] = readSlots(mold,[target])
    batch.push(hit)
    if (hit.raw && !hit.multiple && hit.point) {
      const [x,y] = hit.point
      console.log(JSON.stringify({hit:{slot:names[hit.i-1],x,y}}))
    }
  }
  return batch
}
const reader = createReader(new WebAssembly.Module(wasm),scanSlots)
const config = json(path.join(dir,'config.json'))
const totals = {correct:0,miss:0,wrongCode:0,wrongSlot:0,multiple:0}
const frames = []
for (const [index] of config.views.entries()) {
  const file = String(index).padStart(4,'0')
  const gray = Buffer.alloc(config.width*config.height)
  for (let off=0;off<gray.length;) {
    const n = fs.readSync(0,gray,off,gray.length-off)
    if (!n) throw Error('图像数据不完整')
    off+=n
  }
  const meta = json(path.join(dir,file+'.json'))
  const {width,height,focal_px,theta,phi,fill,slots} = meta
  const start = performance.now()
  const {batch,mask,rc,issue,cabinetId} = await reader.scanLive(gray,width,height,mold,targets,undefined,undefined,undefined,focal_px)
  const ms = performance.now()-start
  const results = names.map((slot,i)=>{
    const expected = slots.find(s=>s.slot===slot).text
    const {raw='',multiple=0,point=null} = batch.find(x=>x.i===i+1)??{}
    const status = multiple?'multiple':!raw?'miss':raw===expected?'correct':
      slots.some(s=>s.text===raw)?'wrongSlot':'wrongCode'
    totals[status]++
    return {slot,expected,raw,status,point}
  })
  frames.push({file,graySha256:digest(gray),theta,phi,fill,ms,rc,mask,issue,cabinetId,results})
  console.log(JSON.stringify({totals,ms,rc,mask}))
}
const report = {seed:config.seed,version:json(path.join(src,'manifest.json')).versionName,wasmSha256:digest(wasm),
  totals,located:frames.filter(f=>f.rc===1).length,meanMs:frames.reduce((s,f)=>s+f.ms,0)/frames.length,frames}
fs.writeFileSync(path.join(dir,'report.json'),JSON.stringify(report,null,2))
