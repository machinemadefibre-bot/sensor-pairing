// Local integration driver. The APK is unmodified. All app requests resolve from the ZIP or the fixture.
const {chromium}=require('playwright'),zip=require('jszip'),sharp=require('sharp')
const crypto=require('node:crypto'),fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const home=__dirname,samples=path.resolve(home,'../../交付/制码工具/样张')
const original=fs.readFileSync(path.join(samples,'12B.png'))
const expected=fs.readFileSync(path.join(samples,'12B.txt'),'utf8').trim().split(/\r?\n/)
const digest=b=>crypto.createHash('sha256').update(b).digest('hex')
const defaults=JSON.parse(fs.readFileSync(path.resolve(home,'../../Android/uni-x/src/domain/defaults.json'),'utf8'))
const origin='https://appassets.androidplatform.net/'
const keys=Object.keys(defaults.t_mold_spec[0].slot_roi_json)
const variants={
    straight:{}, exif6:{roll:270,exif:6}, upside:{exif:3},
    distant:{scale:.55}, screen:{display:1080,scale:.76}, labels:{sheet:'定位码'},
    devices:{sheet:'设备码'}, mirrored:{flip:true}, duplicate:{custom:'extra_corner.png'},
    occluded:{hide:true}, custom:{custom:'two_scale.png'},
    render:{photo:'交付/托盘/托盘预览.png'},paper:{photo:'托盘/plate-2.png'},skin:{photo:'托盘/skin.png'},
    panel:{display:768,scale:.76},roll:{scale:.72,roll:11}
}
async function fixture({sheet,custom,display,scale,flip,hide,roll,exif,photo}){
    let source=photo?fs.readFileSync(path.resolve(home,'../..',photo)):sheet?fs.readFileSync(path.join(samples,sheet+'.png')):custom?fs.readFileSync(path.resolve(home,'../应用12',custom)):original
    if(display)source=await sharp(source).resize({height:display}).png().toBuffer()
    let img=sharp(source)
    if(scale){
        const w=Math.round(3000*scale),h=Math.round(4000*scale),left=Math.floor((3000-w)/2),top=Math.floor((4000-h)/2)
        img=img.resize(w,h).extend({top,left,bottom:4000-h-top,right:3000-w-left,background:'#8c8c8c'})
    }
    if(hide)img=img.composite([{input:{create:{width:260,height:260,channels:3,background:'#555555'}},left:280,top:380}])
    if(flip)img=img.flop()
    if(roll)img=img.rotate(roll)
    if(exif)img=img.withMetadata({orientation:exif})
    return img.jpeg({quality:98}).toBuffer()
}
async function replay(apkPath,names,callback){
    const apk=fs.readFileSync(apkPath)
    let bag=await zip.loadAsync(apk)
    const module=await bag.file('assets/pair.wasm').async('nodebuffer')
    const chromiumPath=process.env.CHROME||'C:/Program Files/Google/Chrome/Application/chrome.exe'
    const browser=await chromium.launch({executablePath:chromiumPath,headless:true})
    const data={apk:digest(apk),wasm:digest(module),base:digest(original),sharp:sharp.versions.sharp,chrome:browser.version(),cases:{}}
    const note=()=>fs.writeFileSync(path.join(home,digest(apk).slice(0,8)+'-'+(process.env.RUN_NAME||'replay')+'.json'),JSON.stringify(data,null,2))
    const mime={css:'text/css',html:'text/html',svg:'image/svg+xml',wasm:'application/wasm',js:'application/javascript',png:'image/png'}
    const jpgs=new Map()
    const page=await browser.newPage({viewport:{width:390,height:794},isMobile:true,hasTouch:true,serviceWorkers:'block'})
    page.setDefaultTimeout(7000)
    const errors=[]
    page.on('pageerror',e=>errors.push(String(e)))
    await page.route('**/*',async r=>{
        const u=r.request().url()
        if(!u.startsWith(origin))return r.abort()
        const n=u.slice(origin.length)
        if(jpgs.has(n))return r.fulfill({body:jpgs.get(n),contentType:'image/jpeg'})
        const f=bag.file('assets/'+n)
        if(!f)return r.abort()
        return r.fulfill({body:await f.async('nodebuffer'),contentType:mime[n.split('.').pop()]})
    })
    await page.addInitScript(()=>{
        window.results=[];window.discarded=[];window.got=false
        window.Host={read:()=>'',readDatabase:()=>localStorage.db||'',writeDatabase:s=>{if(window.failWrites)return false;localStorage.db=s;return true},
            ready:()=>window.ready=true,capture:(one,tag)=>{window.got=one?'single':'all';window.token=tag},
            savePhoto:f=>window.savedPhoto=f,discard:f=>window.discarded.push(f)}
        const Real=window.Worker
        window.Worker=class extends Real {
            constructor(...args){super(...args);this.addEventListener('message',e=>window.results.push(e.data))}
        }
    })
    const el=id=>page.locator('[data-go="'+id+'"]').first()
    try{
        if(callback){
            const replace=async file=>{
                const next=fs.readFileSync(file)
                bag=await zip.loadAsync(next)
                data.upgrade={apk:digest(next),wasm:digest(await bag.file('assets/pair.wasm').async('nodebuffer'))}
            }
            await callback({el,page,origin,jpgs,data,note,replace})
            data.errors=errors;note();assert.deepEqual(errors,[]);return
        }
        for(const n of names){
            const input=await fixture(variants[n])
            const meta=await sharp(input).metadata(),name=crypto.randomUUID()+'.jpg'
            jpgs.set(name,input)
            await page.goto(origin+'index.html')
            await page.waitForFunction(()=>window.ready===true)
            await page.locator('#cabinet input,input#cabinet').first().fill('TEST')
            await el('plan:5').click()
            await el('photo').click()
            assert.equal(await page.evaluate(()=>window.got),'all')
            const result=await page.evaluate(async file=>{
                await window.received(file,window.token)
                await new Promise(r=>requestAnimationFrame(r))
                return {worker:window.results[0],discard:window.discarded.includes(file),
                    cells:document.querySelectorAll('.grid .ok').length,verify:!!document.querySelector('.grid'),
                    notice:document.querySelector('.notice')?.innerText||'',text:document.body.innerText}
            },name)
            const batch=result.worker?.batch||[]
            const diff=batch.filter(a=>a.multiple||expected[a.i]!==a.raw).map(a=>keys[a.i])
            data.cases[n]={input:digest(input),width:meta.width,height:meta.height,exif:meta.orientation||1,diff,...result}
            note()
            console.log(n,JSON.stringify({rc:result.worker?.rc,sharp:result.worker?.sharp,ok:result.cells,diff,notice:result.notice,discard:result.discard}))
            await page.evaluate(()=>localStorage.clear())
        }
        data.errors=errors;note();assert.deepEqual(errors,[])
    }finally{await browser.close()}
}
module.exports={variants,fixture,digest,expected,keys,defaults,replay}
if(require.main===module)replay(process.argv[2]||path.join(home,'121.apk'),process.argv.length>3?process.argv.slice(3):['straight','exif6','upside','distant','screen','labels','occluded','mirrored','duplicate']).catch(e=>{console.error(e);process.exitCode=1})
