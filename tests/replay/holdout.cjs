/* Independent fixed synthetic scenes, derived only from the public demo PNG.
 * No private photo bytes. Do not use the labels below to modify a decoded value. */
const sharp=require('sharp'),fs=require('fs'),path=require('path'),zip=require('jszip'),crypto=require('crypto')
const {keys,expected,defaults,digest}=require('./replay.cjs')
const spec=defaults.t_mold_spec[0],board=[ [470,585],[2550,630],[2335,3250],[550,3275] ]
const source=fs.readFileSync(path.resolve(__dirname,'../../交付/制码工具/样张/12B.png'))
const W=3000,H=4000,frame=b=>sharp(b,{raw:{width:W,height:H,channels:1}})
const sequence=['gradient','glare','lostBL','mirrored','missingB2']
function homography([a,b,c,d]){
    const u=b[0]-c[0],v=d[0]-c[0],s=b[1]-c[1],t=d[1]-c[1]
    const x=a[0]-b[0]+c[0]-d[0],y=a[1]-b[1]+c[1]-d[1]
    const p=(x*t-y*v)/(u*t-v*s),q=(y*u-x*s)/(u*t-v*s)
    const m=b[0]*(1+p)-a[0],l=d[0]*(1+q)-a[0],k=b[1]*(1+p)-a[1],n=d[1]*(1+q)-a[1]
    return {
        direct:(r,h)=>[(m*r+l*h+a[0])/(1+r*p+h*q),(k*r+n*h+a[1])/(1+r*p+h*q)],
        inverse:(x,y)=>{
            const A=m-p*x,B=l-q*x,C=k-p*y,D=n-q*y,det=A*D-C*B
            return [((x-a[0])*D-(y-a[1])*B)/det,((y-a[1])*A-(x-a[0])*C)/det]
        }
    }
}
const geo=homography(board)
async function display(){
    const small=await sharp(source).resize(960,1280).greyscale().raw().toBuffer()
    const out=Buffer.alloc(W*H,213)
    for(let j=0;j<H;j++)for(let i=0;i<W;i++){
        const [a,b]=geo.inverse(i,j),x=(410+a*2180)*.32,y=(510+b*2980)*.32
        if(x<0||x>=959||y<0||y>=1279)continue
        const u=Math.floor(x),v=Math.floor(y),sx=x-u,sy=y-v,k=u+960*v
        out[i+j*W]=Math.round((1-sy)*(small[k]*(1-sx)+small[k+1]*sx)+sy*(small[k+960]*(1-sx)+small[k+961]*sx))
    }
    const smooth=async sigma=>frame(out).blur(sigma).greyscale().raw().toBuffer()
    return [await smooth(1.1),await smooth(2.9)]
}
async function create(scene,[near,far]){
    const b=Buffer.alloc(W*H),glare=scene==='glare'
    for(let j=0;j<H;j++){
        const t=Math.max(0,Math.min(1,(j-2180)/1060)),loss=.10+.38*t
        for(let i=0;i<W;i++){
            const k=i+j*W,d=glare?.33*Math.exp(-((i-610)**2+(j-3220)**2)/(2*330**2)):0
            const v=(1-t)*near[k]+t*far[k]
            let c=(.90-loss)*v+loss*173+13
            if(scene==='lostBL' && (i-550)**2+(j-3275)**2<184**2)c=70
            if(scene==='missingB2' && (i-1470)**2+(j-1810)**2<155**2)c=30
            b[k]=Math.round(c*(1-d)+d*243)
        }
    }
    const stage=frame(b)
    if(scene==='mirrored')stage.flop()
    return stage.jpeg({quality:97}).toBuffer()
}
function reader(wasm){
    const C=new WebAssembly.Instance(new WebAssembly.Module(wasm),{wasi_snapshot_preview1:{random_get(p,n){
        crypto.randomFillSync(new Uint8Array(C.memory.buffer,p,n));return 0
    }}}).exports
    C._initialize()
    const put=s=>Buffer.from(C.memory.buffer).write(s+'\0',C.pairing_get_inputBuffer_bor_byte())
    Object.values(spec.corner_tags_json).forEach(({tag,x,y},i)=>{put(tag);if(!C.tray_wrk_set_marker(i,x,y))throw Error('tag')})
    return async input=>{
        const {data:g,info}=await sharp(input).autoOrient().ensureAlpha().raw().toBuffer({resolveWithObject:true})
        const w=info.width,h=info.height,p=C.vision_wrk_prepare_photoStripe_bor_px(w,h)
        if(!p||info.channels!==4)throw Error('photo')
        for(let y=0;y<h;y+=128){
            const n=Math.min(h-y,128)
            new Uint8Array(C.memory.buffer,p,4*w*n).set(g.subarray(4*w*y,4*w*(y+n)))
            if(!C.vision_wrk_append_photoRow(n))throw Error('stripe')
        }
        const score=C.vision_wrk_calculate_focusScore(),rc=C.vision_wrk_locate_marker(),mask=C.vision_wrk_get_cornerMask_bit(),issue=C.vision_wrk_get_cornerIssue(),wrong=[],missing=[],multi=[]
        C.pairing_reset_deviceList()
        for(let i=1;i<=12;i++)C.pairing_set_targetType(i,i<=6?1:i<=9?2:3)
        if(rc===1)Object.values(spec.slot_roi_json).forEach(({x,y,width,height},i)=>{
            const ptr=C.vision_wrk_read_slot_bor_byte(i,x,y,width,height),buf=Buffer.from(C.memory.buffer)
            if(!ptr)throw Error('slot')
            const raw=buf.toString('utf8',ptr,buf.indexOf(0,ptr)),many=C.vision_wrk_get_ambiguityStatus()
            put(raw);C.pairing_assign_device(i,0,-1)
            if(many){C.pairing_mark_multipleCode(i);multi.push(keys[i])}
            if(!raw)missing.push(keys[i])
            if(raw&&raw!==expected[i])wrong.push(keys[i])
        })
        const lock=rc===1&&C.pairing_get_pairedDeviceCount_elem()===12
        C.vision_wrk_release_photo()
        return {score,rc,mask,issue,missing,multi,wrong,ready:lock}
    }
}
async function load(file){
    const bytes=fs.readFileSync(file)
    return file.endsWith('.apk')?await (await zip.loadAsync(bytes)).file('assets/pair.wasm').async('nodebuffer'):bytes
}
module.exports={load,reader,display,create,sequence}
if(require.main===module)(async()=>{
    const wasm=await load(process.argv[2]||'123.apk'),probe=reader(wasm)
    const record={source:digest(source),fixtureDriver:digest(fs.readFileSync(__filename)),wasm:digest(wasm),cases:{}}
    const base=await display()
    for(const scene of sequence){
        const b=await create(scene,base),result=await probe(b)
        const expectedReady=['gradient','glare'].includes(scene)
        const falseAccept=result.ready&&(!expectedReady||result.wrong.length!==0)
        record.cases[scene]={sha:digest(b),...result,expectedReady,falseAccept}
        console.log(scene,JSON.stringify(result),falseAccept)
    }
    fs.writeFileSync('holdout-'+digest(wasm).slice(0,8)+'.json',JSON.stringify(record,null,2))
})().catch(e=>{console.error(e.name,e.message);process.exitCode=1})
