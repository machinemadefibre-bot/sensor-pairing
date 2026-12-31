const {variants,fixture,digest,expected,keys,defaults}=require('./replay.cjs')
const sharp=require('sharp'),zip=require('jszip'),fs=require('fs'),crypto=require('crypto'),path=require('path'),assert=require('assert/strict')
async function detector(apk){
    const bytes=fs.readFileSync(apk)
    const wasm=apk.endsWith('.wasm')?bytes:await (await zip.loadAsync(bytes)).file('assets/pair.wasm').async('nodebuffer')
    const e=new WebAssembly.Instance(new WebAssembly.Module(wasm),{wasi_snapshot_preview1:{random_get(p,n){crypto.randomFillSync(new Uint8Array(e.memory.buffer,p,n));return 0}}}).exports
    e._initialize()
    const spec=defaults.t_mold_spec[0]
    Object.values(spec.corner_tags_json).forEach(({tag,x,y},i)=>{
        Buffer.from(e.memory.buffer).write(tag+'\0',e.pairing_get_inputBuffer_bor_byte())
        assert(e.tray_wrk_set_marker(i,x,y))
    })
    return async function probe(input,slots=false){
        const {data,info}=await sharp(input).autoOrient().ensureAlpha().raw().toBuffer({resolveWithObject:true})
        const {width:w,height:h}=info
        assert.equal(info.channels,4)
        const p=e.vision_wrk_prepare_photoStripe_bor_px(w,h);assert(p)
        for(let y=0;y<h;y+=128){
            const n=Math.min(h-y,128),bytes=n*w*4
            new Uint8Array(e.memory.buffer,p,bytes).set(data.subarray(y*w*4,y*w*4+bytes))
            assert(e.vision_wrk_append_photoRow(n))
        }
        const score=e.vision_wrk_calculate_focusScore(),rc=e.vision_wrk_locate_marker(),mask=e.vision_wrk_get_cornerMask_bit?.(),issue=e.vision_wrk_get_cornerIssue?.()
        const diff=[]
        if(slots && rc===1)Object.values(spec.slot_roi_json).forEach(({x,y,width,height},i)=>{
            const p=e.vision_wrk_read_slot_bor_byte(i,x,y,width,height),mem=Buffer.from(e.memory.buffer)
            const raw=mem.toString('utf8',p,mem.indexOf(0,p))
            if(raw!==expected[i]||e.vision_wrk_get_ambiguityStatus())diff.push([keys[i],raw,e.vision_wrk_get_ambiguityStatus()])
        })
        e.vision_wrk_release_photo()
        return {input:digest(input),wasm:digest(wasm),w,h,score,rc,mask,issue,diff:slots?diff:undefined}
    }
}
module.exports={detector}
if(require.main===module)(async()=>{
    const probe=await detector(process.argv[2]||'121.apk')
    const data={}
    for(const n of process.argv.slice(3)){
        const r=await probe(await fixture(variants[n]),false)
        data[n]=r
        console.log(n,JSON.stringify(r))
    }
    fs.writeFileSync((process.env.RUN_NAME||'locate')+'.json',JSON.stringify(data,null,2))
})().catch(e=>{console.error(e);process.exitCode=1})
