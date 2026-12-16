import fs from 'node:fs'
import {createReader} from '../../uni-x/src/domain/scan.js'
const spec=JSON.parse(fs.readFileSync('uni-x/src/domain/defaults.json')).t_mold_spec[0]
const mold={corners:Object.values(spec.corner_tags_json),roi:Object.values(spec.slot_roi_json)}
const engine=createReader(new WebAssembly.Module(fs.readFileSync(process.argv[2])))
const targets=process.argv[3]?mold.roi.map((_,i)=>({i,j:i})):[]
for(const name of fs.readdirSync('out/skew22')){
 const im=fs.readFileSync('out/skew22/'+name)
 const start=performance.now()
 const r=await engine.scanLive(im,1200,1600,mold,targets)
 console.log(name,r.rc,r.mask,r.issue,r.batch.filter(x=>x.raw).length,Math.round(performance.now()-start))
}
