const {chromium}=require('playwright')
const fs=require('node:fs'),assert=require('node:assert/strict'),path=require('node:path')
const crypto=require('node:crypto')
const root=path.resolve(__dirname,"..")
const sample=path.resolve(root,"../交付/制码工具/样张/12B.png")
const web="https://appassets.androidplatform.net/"
async function bench(browser,dir){
  const page=await browser.newPage({viewport:{width:390,height:790},deviceScaleFactor:2,isMobile:true,hasTouch:true})
  const error=[]
  let workers=0
  page.on("pageerror",e=>error.push(e.message))
  page.on("worker",()=>workers++)
  await page.route("**/*",route=>{
    const u=route.request().url()
    assert(u.startsWith(web))
    const name=u.substring(web.length)
    return route.fulfill({path:name.endsWith(".jpg")?sample:path.resolve(dir,name)})
  })
  await page.addInitScript(()=>{
    window.Host={
      ready(){window.ready=performance.now()},
      read(){return ""},readDatabase(){return ""},
      write(){return true},writeDatabase(){return true},writeDatabasePages(){return true},discard(){},
      choose(){
        window.measured=null
        requestAnimationFrame(()=>{
          const start=performance.now()
          let last=start,max=0,count=0,paint=false
          function poll(){
            const now=performance.now()
            count++
            max=Math.max(max,now-last);last=now
            if(paint){window.measured={toGridMs:+(now-start).toFixed(1),maxFrameGapMs:+max.toFixed(1),frames:count};return}
            paint=!!document.querySelector(".grid")
            requestAnimationFrame(poll)
          }
          requestAnimationFrame(poll)
          received(crypto.randomUUID()+".jpg")
        })
      }
    }
  })
  await page.goto(web+"index.html")
  const click=id=>page.locator('[data-go="'+id+'"]').first().click()
  await page.waitForFunction(()=>window.ready>0)
  const readyMs=await page.evaluate(()=>window.ready)
  await page.locator("#cabinet input,input#cabinet").first().fill("AH01")
  await click("plan:5")
  const runs=[]
  for(let i=0;i<4;i++){
    if(i)await click("retake")
    await click("album")
    await page.waitForFunction(()=>!!window.measured)
    assert.equal(await page.locator('.grid .ok').count(),12)
    runs.push(await page.evaluate(()=>window.measured))
  }
  assert.deepEqual(error,[])
  await page.close()
  const med=key=>runs.slice(1).map(r=>r[key]).sort((x,y)=>x-y)[1]
  return {dir,wasm:crypto.createHash("sha256").update(fs.readFileSync(path.resolve(dir,"pair.wasm"))).digest("hex"),
    workers,readyMs:+readyMs.toFixed(1),runs,toGridMs:med("toGridMs"),maxFrameGapMs:med("maxFrameGapMs")}
}
;(async()=>{
  const browser=await chromium.launch({executablePath:process.env.CHROME||"C:/Program Files/Google/Chrome/Application/chrome.exe",headless:true})
  const data={version:browser.version(),runs:[]}
  try{
    for(const dir of process.argv.slice(2))data.runs.push(await bench(browser,dir))
    console.log(JSON.stringify(data,null,2))
  }finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1})
