// Run the signed page and inline Worker against local fixtures. No screenshots or raw values in reports.
const {chromium}=require('playwright'),zip=require('jszip'),sharp=require('sharp')
const fs=require('node:fs'),assert=require('node:assert/strict')
const {list,sample,digest,expected}=require('./scenes.cjs')
const origin='https://appassets.androidplatform.net/'
const [image,archive='../交付/传感器配对.apk',localImage]=process.argv.slice(2)
const mime={css:'text/css',html:'text/html',svg:'image/svg+xml',wasm:'application/wasm',js:'application/javascript',png:'image/png'}
async function main(){
  const apk=fs.readFileSync(archive),bag=await zip.loadAsync(apk)
  const browser=await chromium.launch({executablePath:process.env.CHROME||'C:/Program Files/Google/Chrome/Application/chrome.exe',headless:true,args:['--disable-background-networking','--disable-sync']})
  const report={apk:digest(apk),chrome:browser.version(),cases:{}}
  const simd=!!bag.file('assets/pair-simd.wasm')
  async function one(input,fallback,closeUp){
    const meta=await sharp(input).metadata()
    const page=await browser.newPage({viewport:{width:390,height:794},isMobile:true,hasTouch:true,serviceWorkers:'block',offline:true})
    const requested=[],errors=[]
    page.on('pageerror',e=>errors.push(e.name))
    await page.route('**/*',async r=>{
      const u=r.request().url()
      if(!u.startsWith(origin)){errors.push('external');return r.abort()}
      const n=u.slice(origin.length)
      if(n==='frame.jpg')return r.fulfill({body:input,contentType:'image/'+meta.format})
      if(n==='clipped.png')return r.fulfill({body:closeUp,contentType:'image/png'})
      const f=bag.file('assets/'+n)
      if(!f)return r.abort()
      let body=await f.async('nodebuffer')
      if(/^pair(-simd)?\.wasm$/.test(n)){
        requested.push(n)
        if(fallback&&n==='pair-simd.wasm')body=body.subarray(0,7) // real compiler rejection
      }
      return r.fulfill({body,contentType:mime[n.split('.').pop()]})
    })
    await page.addInitScript(()=>{
      window.results=[]
      window.Host={read:()=>'',readDatabase:()=>localStorage.db||'',writeDatabase:s=>{localStorage.db=s;return true},ready:()=>window.ready=true,capture:(one,tag)=>window.token=tag,discard:()=>window.discarded=true}
      const W=window.Worker
      window.Worker=class extends W{
        constructor(...args){super(...args);this.addEventListener('message',e=>window.results.push(e.data))}
      }
    })
    await page.goto(origin+'index.html')
    await page.waitForFunction(()=>window.ready===true)
    const click=id=>page.locator('[data-go="'+id+'"]').first().click()
    const plan=Number(process.env.PLAN??5)
    if(await page.locator('[data-go="cabinet"]').count()){
      await click('cabinet');await click('cabinet:0')
      const plans=require('../uni-x/src/domain/defaults.json').t_point_template
      const count=plans[plan].point_count
      await click('count:'+count)
      if(plans.filter(p=>p.point_count===count).length>1)await click('plan:'+plan)
    }else{
      await page.locator('#cabinet input,input#cabinet').first().fill('REPLAY')
      await click('plan:'+plan)
    }
    await click('photo')
    const info=await page.evaluate(async values=>{
      const start=performance.now()
      await window.received('frame.jpg',window.token)
      await new Promise(requestAnimationFrame)
      const r=window.results[0]||{}
      return {workerReplies:window.results.length,ms:Math.round(performance.now()-start),size:r.size,sharp:r.sharp,rc:r.rc,
        mask:r.mask,issue:r.issue,readSlots:r.batch?.filter(p=>!!p.raw).map(p=>p.i),conflicts:r.batch?.filter(p=>p.multiple).map(p=>p.i),
        wrong:r.batch?.filter(p=>p.raw&&p.raw!==values[p.i]).map(p=>p.i),verify:!!document.querySelector('.grid'),
        accepted:document.querySelectorAll('.grid .ok').length,failed:!!document.querySelector('[data-go=failures]'),
        canExport:!!document.querySelector('[data-go=savePhoto]'),discarded:!!window.discarded}
    },expected)
    if(closeUp){
      await click('check:1')
      await click('fixPhoto')
      info.rescan=await page.evaluate(async()=>{
        await window.received('clipped.png',window.token)
        await new Promise(requestAnimationFrame)
        const parsed=window.results.at(-1)
        return {multiple:parsed.multiple,hasRaw:!!parsed.raw,canRetry:!!document.querySelector('[data-go=retry]')}
      })
      if(info.rescan.canRetry)await click('failureClose')
    }
    if(await page.locator('[data-go=lock]').count())await click('lock')
    info.canConfirm=!!await page.locator('[data-go=confirm]').count()
    await page.close()
    assert.deepEqual(errors,[])
    assert.deepEqual(requested,simd?(fallback?['pair-simd.wasm','pair.wasm']:['pair-simd.wasm']):['pair.wasm'])
    assert.equal(info.workerReplies,1)
    const wasm=await bag.file('assets/'+requested.at(-1)).async('nodebuffer')
    return {input:digest(input).slice(0,8),requested,wasm:digest(wasm),format:meta.format,width:meta.width,height:meta.height,orientation:meta.orientation||1,...info}
  }
  try{
    if(image!=='--suite'){
      console.log(JSON.stringify({...report,...await one(fs.readFileSync(image),false)}))
      return
    }
    const run=async(name,bytes,fallback=false,closeUp)=>{
      const result=await one(bytes,fallback,closeUp)
      report.cases[name]=result
      console.error(name,result.rc,result.mask,result.accepted,result.canConfirm,result.wrong)
    }
    for(const name of list)await run(name,sample(name))
    const dir=require('node:path').resolve(__dirname,'../../test-inputs/独立验收13')
    const b=fs.readFileSync(dir+'/low-one.gray')
    const closeUp=await sharp(b.subarray(8),{raw:{width:b.readUInt32LE(),height:b.readUInt32LE(4),channels:1}}).png().toBuffer()
    await run('low',fs.readFileSync(dir+'/low.png'),false,closeUp)
    if(localImage)await run('capture',fs.readFileSync(localImage))
    if(simd)await run('fallback',sample('base'),true)
    console.log(JSON.stringify(report,null,2))
    for(const [name,r] of Object.entries(report.cases)){
      const full=['base','fallback','gradient','glare','tilt'].includes(name)
      const reject=['corner','mirrored','lostBL'].includes(name)
      assert.deepEqual(r.wrong,[],name)
      assert.equal(r.canConfirm,full,name)
      assert.equal(r.verify,!reject,name)
      if(reject){assert.ok(r.rc<0&&r.canExport,name);continue}
      assert.equal(r.mask,15,name)
      if(name==='low')assert.deepEqual(r.rescan,{multiple:1,hasRaw:false,canRetry:true})
      assert.deepEqual(r.conflicts,({collision:[10],low:[1]})[name]||[],name)
      const slots=expected.map((_,i)=>i).filter(i=>!({low:[0,1],collision:[10],missingB2:[5]})[name]?.includes(i))
      assert.deepEqual([...r.readSlots].sort((a,b)=>a-b),name==='capture'?[]:slots,name)
    }
  }finally{await browser.close()}
}
main().catch(e=>{console.error(e.name,e.code,e.message);process.exitCode=1})
