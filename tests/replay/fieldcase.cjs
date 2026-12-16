/* Local read-only input analysis. No source bytes or decoded IDs are written to the report. */
const path=require('node:path'),fs=require('node:fs'),cp=require('node:child_process'),sharp=require('sharp')
const {detector}=require('./locate.cjs')
const {digest,defaults,keys,expected}=require('./replay.cjs')
const spec=defaults.t_mold_spec[0]
const anchors=Object.values(spec.corner_tags_json).map(c=>c.tag)
function inspect(bytes){
    const records=JSON.parse(cp.execFileSync('python',['-B','oracle.py'],{input:bytes,encoding:'utf8'}))
    return records.map(({text,position})=>{
        const corners=position.split(' ').map(p=>p.split('x').map(Number))
        const norm=points=>points.map((pt,i)=>Math.hypot(pt[0]-points[(i+1)%4][0],pt[1]-points[(i+1)%4][1]))
        const lens=norm(corners),id=anchors.indexOf(text),slot=expected.indexOf(text)
        const label=id>=0?anchors[id].slice(-2):slot>=0?'demo-'+keys[slot]:text.startsWith('MOLD')?'unmatched marker':'other'
        return {label,x:Math.round(corners.reduce((s,a)=>s+a[0],0)/4),y:Math.round(corners.reduce((s,a)=>s+a[1],0)/4),side:Math.round(lens.reduce((s,a)=>s+a,0)/4),corners}
    })
}
async function caseReport(file,apk,save=false){
    const bytes=fs.readFileSync(file),meta=await sharp(bytes).metadata()
    const records=inspect(bytes)
    const run=await detector(apk)
    const {diff,...image}=await run(bytes,true)
    const output={...image,encoded:[meta.width,meta.height],exif:meta.orientation??1,independent:records,
        unresolved:diff?.map(([slot,raw,multiple])=>({slot,other:!!raw,multiple}))}
    if(save)fs.writeFileSync('field-'+digest(bytes).slice(0,8)+'-'+image.wasm.slice(0,8)+'.json',JSON.stringify(output,null,2))
    return output
}
async function composition(file){
    const {info,data}=await sharp(file).autoOrient().resize({width:105,height:75,fit:'fill'}).grayscale().raw().toBuffer({resolveWithObject:true})
    const steps='@%#*+=-:. '
    return Array.from({length:info.height},(_,i)=>Array.from(data.subarray(i*info.width,(i+1)*info.width),v=>steps[Math.floor(v*steps.length/256)]).join('')).join('\n')
}
module.exports={caseReport,inspect,composition}
if(require.main===module)(async()=>{
    const [, ,src,apk='123.apk']=process.argv
    const out=await caseReport(src,apk,true)
    if(!process.env.NO_PREVIEW)console.log(await composition(src))
    console.log(JSON.stringify({...out,independent:out.independent.map(({corners,...r})=>r)},null,2))
})().catch(e=>{console.error(e.name,e.code);process.exitCode=1})
