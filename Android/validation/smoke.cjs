const {chromium}=require('playwright');
const sharp=require('sharp');
const path=require("path"),fs=require("fs"),assert=require("assert").strict;
const base=path.resolve(__dirname,".."),out=process.env.PAIR_OUT||path.join(base,"out");
fs.mkdirSync(out,{recursive:true});
const web=process.env.PAIR_WEB;
const archive=process.env.PAIR_APK||path.resolve(base,"../交付/传感器配对.apk");
const png=process.env.PAIR_SAMPLE||path.resolve(base,"../交付/项目制码数据/东厂区/AH01.png");
const [a1,b1]=fs.readFileSync(png.replace(/\.png$/i,".txt"),"utf8").split(/\r?\n/);
(async()=>{
 const {cabinetLedger}=await import("./storage-fixture.mjs");
 const initial=await cabinetLedger();
 const apk=web?null:await require("jszip").loadAsync(fs.readFileSync(archive));
 const {data:gray,info:{width,height}}=await sharp(png).resize({height:2560}).greyscale().raw().toBuffer({resolveWithObject:true});
 if(process.env.RECOVERY){
   const image=sharp(png);
   const {width,height}=await image.metadata();
   const top=Math.round(height/10);
   await image.extract({left:0,top,width,height:height-top}).jpeg({quality:98}).toFile(path.join(out,"retry.jpg"));
 }
 const browser=await chromium.launch({executablePath:process.env.CHROME||"C:/Program Files/Google/Chrome/Application/chrome.exe",headless:true});
 try {
 const page=await browser.newPage({viewport:{width:390,height:790},deviceScaleFactor:2,isMobile:true,hasTouch:true});
 page.setDefaultTimeout(3800);
 const errors=[];page.on("pageerror",e=>errors.push(e.message));
 page.on("requestfailed",r=>console.log("request failed",r.url().slice(0,140)));
 await page.route("**/*",async route=>{
   const url=new URL(route.request().url());if(url.origin!=="https://appassets.androidplatform.net"){errors.push(url.origin);return route.abort();}const name=url.pathname.slice(1);
   const core=/^pair(-simd)?\.wasm$/.test(name)
   if(name.startsWith("live/"))return route.fulfill({body:gray,contentType:"application/octet-stream"})
   if(!core&&!name.match(/^(assets\/|static\/|index.html|fixture.*\.jpg|retry.jpg)/)){ console.log("INTERCEPTED",route.request().url()); return route.abort();}
   if(name==="retry.jpg")return route.fulfill({path:path.join(out,"retry.jpg"),contentType:"image/jpeg"})
   if(name.startsWith("fixture"))return route.fulfill({path:png,contentType:"image/png"});
   if(web)return route.fulfill({path:path.join(web,name)});
   const entry=apk.file("assets/"+name);
   if(!entry)return route.abort();
   const mime={css:"text/css",html:"text/html",svg:"image/svg+xml",wasm:"application/wasm",js:"application/javascript",png:"image/png"};
   return route.fulfill({body:await entry.async("nodebuffer"),contentType:mime[name.split(".").pop()]});
 });
 await page.addInitScript(initial=>{window.Host={
    ready(){},
    readDatabase(){return localStorage.sql||initial},
    writeDatabase(s){localStorage.sql=s;return true;},
    save(name,type,contents){window.download={name,type,contents};},discard(file){window.dropped=file},savePhoto(file){window.chosen=file},
    choose(text,tag){setTimeout(()=>received(window.albumFile||"fixture.jpg",tag),0)},
    capture(one,tag){window.liveTag=tag;window.results=[]},
    photograph(tag){setTimeout(()=>received("fixture-install.jpg",tag),0)},
    liveResult(tag,id,points,action,caption){
      window.results.push([id,JSON.parse(points).length,action,caption]);
      if(action==="done"){liveStop(tag);received("fixture.jpg",tag,id)}
    }
 }},initial);
 await page.goto("https://appassets.androidplatform.net/index.html");
 const click=async id=>page.locator('[data-go="'+id+'"]').first().click();
 const selectCabinet=async no=>{await click("cabinet");await page.locator(".choice").filter({hasText:no}).click()};
 const shot=name=>page.screenshot({path:path.join(out,name+".png")});
 const field=async(id,s)=>page.locator("#"+id+" input, input#"+id).first().fill(s);
 await page.waitForSelector("[data-go=manual]",{timeout:10000}).catch(async e=>{console.log(await page.innerText("body"),errors);throw e})
 console.log(await page.innerText("body"));
 await shot("startup");
 await click("manual");
 assert.equal(await page.locator("#cabinet input, input#cabinet").first().inputValue(),"");
 assert.equal(await page.locator("#cabname input, input#cabname").first().inputValue(),"");
 await page.evaluate(()=>window.back());
 await selectCabinet("AH01");assert.equal(await page.locator(".placement.legacy .place").count(),12);
 if(process.env.RECOVERY){
   await page.evaluate(()=>{window.albumFile="retry.jpg"})
   await click("album")
   await page.waitForSelector('[data-go="savePhoto"]',{timeout:12000})
   console.log(await page.innerText(".sheet"))
   assert.match(await page.innerText(".sheet"),/左上 TL/)
   await shot("failure")
   await click("savePhoto")
   assert.equal(await page.evaluate(()=>window.chosen),"retry.jpg")
   assert.equal(await page.evaluate(()=>window.dropped),undefined)
   await page.reload();await click("failures")
   await click("retry");await page.waitForSelector('[data-go="savePhoto"]',{timeout:12000})
   assert.match(await page.innerText(".sheet"),/左上 TL/)
   await click("failureClose");await selectCabinet("AH02")
   await click("failures");await click("retry")
   assert.match(await page.innerText(".notice"),/原柜号/)
   await click("clearFailure");await click("clearConfirmed")
   assert.equal(await page.evaluate(()=>window.dropped),"retry.jpg")
   await page.reload();await page.waitForSelector('[data-go="photo"]')
   assert.equal(await page.locator('[data-go="failures"]').count(),0)
   await selectCabinet("AH01")
   console.log("PHOTO_RECOVERY_PASS")
 }
 await shot("home");
 await click("room");await shot("room");await page.evaluate(()=>window.back());
 await page.emulateMedia({colorScheme:"dark"});await page.waitForTimeout(300);await shot("home-dark");
 await click("room");await shot("room-dark");await page.evaluate(()=>window.back());
 await click("photo");
 await page.evaluate(([w,h])=>liveFrame(window.liveTag,1,w,h),[width,height]);

 assert.deepEqual(await page.evaluate(()=>window.results),[[1,12+4,"done","AH01"]]);
 await click("confirm");
 await page.waitForSelector('[data-go="startGuide"]');
 assert.match(await page.innerText(".sheet"),/已锁定/);
 await shot("locked-dark");await click("startGuide");
 await click("installPhoto");await click("installUse");
 await click("installPreview");await page.waitForSelector('[data-go="savePhoto"]');
 await page.evaluate(()=>window.back());
 await click("installed");await page.evaluate(()=>window.back());
 await page.waitForSelector('[data-go="details"]');
 await shot("saved-dark");
 await page.emulateMedia({colorScheme:"light"});await page.waitForTimeout(300);await shot("saved");
 await click("details");await shot("details");
 await page.emulateMedia({colorScheme:"dark"});await page.waitForTimeout(180);await shot("details-dark");
 await click("correct");await shot("verify-dark");
 await page.emulateMedia({colorScheme:"light"});await page.waitForTimeout(300);await shot("verify");
 assert.equal(await page.locator(".grid .ok").count(),12);
 await click("swap");await click("exchange");await click("correct");
 const first=page.locator('[data-go="check:1"]');
 assert.ok((await first.innerText()).includes(b1.slice(-4)));
 await click("check:1");await field("raw",a1);await click("apply");
 assert.equal(await page.locator(".grid .ok").count(),10);
 for(const i of [1,2])assert.match(await page.locator('[data-go="check:'+i+'"]').innerText(),/编号重复/);
 await click("check:1");await field("raw",b1);await click("apply");
 await click("correct");await click("swap");await click("exchange");await click("back");
 await click("export");await click("write:0");
 const wb=await page.evaluate(()=>download);
 fs.writeFileSync(path.join(out,"sheet.json"),wb.contents);
 await click("next");
 // The current tray carries a cabinet type. The door code identifies an individual cabinet.
 const {cabinetFromCode}=await import("../uni-x/src/domain/catalog.js");
 const {readCabinet}=await import("../uni-x/src/contracts/catalog.js");
 const locked={project:"东厂区",room:"1号配电室",cabinet:"AH02",photos:["fixture.jpg"]};
 assert.match(cabinetFromCode("AH01",readCabinet,[],locked).error,/柜号不符.*AH01/);
 await selectCabinet("AH02");
 await click("config");await field("cabinet_type","KYN61");await click("configSave");
 await click("album");
 await page.waitForSelector('[data-go="savePhoto"]',{timeout:12000});
 assert.match(await page.innerText(".sheet"),/柜型不符.*KYN28.*KYN61/);
 assert.equal(await page.locator(".grid").count(),0);
 assert.deepEqual(errors,[]);console.log("OFFLINE_UI_PASS");
 const image=await page.evaluate(()=>localStorage.sql);
 assert(image)
 if(process.env.PAIR_OUT)fs.writeFileSync(path.join(out,"used.sqlite"),Buffer.from(image,'base64'))
 }finally{await browser.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});
