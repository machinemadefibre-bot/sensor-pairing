/* Place a second, different, same-type public demo code fully inside A4.
   The original remains in its slot. No real imagery or user IDs. */
const {load,reader,display,create}=require('./holdout.cjs')
const fs=require('fs'),sharp=require('sharp'),assert=require('assert/strict')
const {inspect}=require('./fieldcase.cjs'),{digest,expected,keys,replay}=require('./replay.cjs')
const frame=buf=>sharp(buf,{raw:{width:3000,height:4000,channels:1}})
async function challenge(corner=false){
    if(corner){
        const chip=await sharp('../../交付/制码工具/样张/12B.png').extract({left:280,top:3360,width:260,height:260}).resize(180).png().toBuffer()
        const b=await create('glare',await display())
        return sharp(b).composite([{input:chip,left:719,top:3185}]).jpeg({quality:98}).toBuffer()
    }
    const source=fs.readFileSync('../应用12/mixed.gray').subarray(8)
    const chip=await frame(source).extract({left:550,top:2990,width:180,height:180}).resize(150).png().toBuffer()
    const b=await create('gradient',await display())
    return sharp(b).composite([{input:chip,left:816,top:2880}]).jpeg({quality:98}).toBuffer()
}
module.exports={challenge}
if(require.main===module)(async()=>{
    const corner=process.argv.includes('--corner')
    const apk=process.argv[2],wasm=await load(apk),image=await challenge(corner)
    const g=await sharp(image).grayscale().raw().toBuffer(),m=await frame(g).blur(3).greyscale().raw().toBuffer()
    const hi=Buffer.alloc(g.length)
    for(let i=0;i<hi.length;i++)hi[i]=Math.max(0,Math.min(255,3*g[i]-2*m[i]))
    const anchors=inspect(await frame(hi).png().toBuffer()).filter(x=>x.x<950&&(corner?x.y>3150:x.y>2850&&x.y<3050))
    const r={wasm:digest(wasm),input:digest(image),anchors,scan:await reader(wasm)(image)}
    console.log(JSON.stringify(r))
    const name=corner?'corner':'collision'
    fs.writeFileSync(name+'-'+r.wasm.slice(0,8)+'.json',JSON.stringify(r,null,2))
    assert.equal(anchors.length,2)
    if(!process.argv.includes('--ui'))return
    process.env.RUN_NAME=name
    await replay(apk,[],async({el,page,origin,jpgs,data})=>{
        const key='fixture.jpg'
        jpgs.set(key,image)
        await page.goto(origin+'index.html')
        await page.waitForFunction(()=>window.ready===true)
        await page.locator('#cabinet input,input#cabinet').first().fill('K01')
        await el('plan:5').click();await el('photo').click()
        const {batch,rc,lock,ok}=await page.evaluate(async name=>{
            await window.received(name,window.token)
            await new Promise(r=>requestAnimationFrame(r))
            const w=window.results.at(-1)
            return {batch:w.batch,rc:w.rc,lock:document.querySelector('[data-go=lock]')?.innerText||'',
                ok:document.querySelectorAll('.grid .ok').length}
        },key)
        data.cases.challenge={input:digest(image),rc,lock,ok,
            wrong:batch.filter(a=>a.raw&&a.raw!==expected[a.i]).map(a=>keys[a.i]),
            multi:batch.filter(a=>a.multiple).map(a=>keys[a.i])}
        console.log(JSON.stringify(data.cases.challenge))
    })
})().catch(e=>{console.error(e.name,e.code);process.exitCode=1})
