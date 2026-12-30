export {Transition as Motion} from 'vue'
import {createPorts} from '../contracts/ports.js'
import {openStore} from '../storage/index.js'
import defaults from '../domain/defaults.json'
import projects from '../domain/projects.json'
import {compileCatalog,previewCatalog} from '../domain/catalog.js'
import {readCatalog,readCabinet} from '../contracts/catalog.js'
import {exportFiles} from './export.js'
import {bindPairing} from '../domain/pairing.js'
import {imageRows} from './image.js'
import {createReader} from '../domain/scan.js'
import ScanWorker from './scan.worker.js?worker&inline'

export function fitLockSummary(){
  const summary=document.querySelector('.scrim:not(.panel-leave-active) .lockSummary')
  const fields=Array.from(summary.children)
  function fit(){
    const spacing=parseFloat(getComputedStyle(summary).columnGap)*(fields.length-1)
    const width=fields.reduce((sum,field)=>sum+field.getBoundingClientRect().width,spacing)
    summary.classList.toggle('inline',width<=summary.getBoundingClientRect().width)
  }
  fit()
  const observer=window.ResizeObserver?new ResizeObserver(fit):null
  for(const field of fields)observer?.observe(field)
  window.addEventListener('insetschange',fit)
  return ()=>{
    observer?.disconnect()
    window.removeEventListener('insetschange',fit)
  }
}

export function fitMenu(){
  const anchor=document.querySelector('.selectors.open')
  const row=anchor.querySelector('.selectorRow')
  const menu=anchor.querySelector('.dropdown:not(.menu-leave-active)')
  const choices=menu.getElementsByClassName('choice')
  function measure(){
    if(choices.length<3)return
    const first=choices[0].getBoundingClientRect(),third=choices[2].getBoundingClientRect()
    menu.style.setProperty('--choice-limit',third.top-first.top+third.height/2+'px')
  }
  function fit(){
    const rect=anchor.getBoundingClientRect()
    const free=innerHeight-bottomInset-(getComputedStyle(row).flexDirection==='column'?rect.top:rect.bottom)-14
    const docked=free<Math.min(190,innerHeight*.45)
    menu.parentElement.classList.toggle('docked',docked)
    menu.classList.toggle('docked',docked)
    menu.style.setProperty('--below',free+'px')
    measure()
  }
  fit()
  const observer=choices.length>=3&&window.ResizeObserver?new ResizeObserver(measure):null
  if(observer)for(let i=0;i<3;i++)observer.observe(choices[i])
  window.addEventListener('insetschange',fit)
  window.addEventListener('scroll',fit)
  return ()=>{
    observer?.disconnect()
    window.removeEventListener('insetschange',fit)
    window.removeEventListener('scroll',fit)
  }
}

let nativeInsets=[],bottomInset=0
function fitWindow(){
  const [left=0,top=0,right=0,bottom=0,width=innerWidth,height=innerHeight,ime=0,gesture=0]=nativeInsets
  const x=innerWidth/width,y=innerHeight/height
  const viewport=window.visualViewport
  const visible=viewport?viewport.offsetTop+viewport.height:innerHeight
  const keyboard=Math.max(ime*y,innerHeight-visible)
  bottomInset=Math.max(bottom*y,gesture*y,keyboard)
  const style=document.documentElement.style
  style.setProperty('--safe-left',left*x+'px')
  style.setProperty('--safe-top',top*y+'px')
  style.setProperty('--safe-right',right*x+'px')
  style.setProperty('--safe-bottom',bottom*y+'px')
  style.setProperty('--gesture',gesture*y+'px')
  style.setProperty('--keyboard',keyboard+'px')
  const field=document.activeElement?.closest('.sheet .input')
  field?.scrollIntoView({block:'nearest',inline:'nearest'})
  window.dispatchEvent(new Event('insetschange'))
}

async function loadCore(path){
  const response=await fetch(path)
  return WebAssembly.compile(await response.arrayBuffer())
}

export async function connect(received,importList,back,adapters={}){
  window.windowInsets=(...insets)=>{nativeInsets=insets;fitWindow()}
  window.addEventListener('resize',fitWindow)
  window.visualViewport?.addEventListener('resize',fitWindow)
  window.windowInsets(...JSON.parse(window.Host?.windowInsets?.()||'[]'))
  window.importList=importList
  window.back=back
  window.motionScale=()=>document.documentElement.style.setProperty('--motion',window.Host?.motionScale?.()??1)
  window.motionScale()
  let route=null
  window.routeBack=(progress,direction,vertical)=>{
    if(progress===0)route=document.querySelector('.route.front:not(.route-leave-active)')
    if(!route)return
    const node=route
    if(progress<0){
      route=null
      if(progress===-2)return
      const start=getComputedStyle(node)
      const from={transform:start.transform,borderRadius:start.borderRadius}
      node.classList.remove('dragging')
      node.style.removeProperty('--exit')
      if(node.animate)node.animate([from,{transform:'none',borderRadius:'0px'}],
        {duration:200*(window.Host?.motionScale?.()??1),easing:'cubic-bezier(.05,.7,.1,1)'})
      return
    }
    node.style.setProperty('--tx',`calc(${direction*progress} * max(0px, 5vw - 8px))`)
    node.style.setProperty('--ty',`calc(${progress} * clamp(min(0px, 8px - 5vh), ${vertical}px, max(0px, 5vh - 8px)))`)
    node.style.setProperty('--zoom',String(1-.1*progress))
    node.style.setProperty('--corner',28*progress+'px')
    node.style.setProperty('--exit',direction*32+'%')
    node.classList.add('dragging')
  }
  let layer=null
  window.panelBack=(progress)=>{
    if(progress===0)layer=document.querySelector('.dropdown:not(.menu-leave-active),.scrim:not(.panel-leave-active) .sheet')
    if(!layer)return
    const node=layer
    if(progress<0){
      layer=null
      if(progress===-2)return
      const prop=node.classList.contains('dropdown')?'clipPath':'transform'
      const start=getComputedStyle(node)[prop]
      node.style.removeProperty('--drag')
      const end=prop==='clipPath'?'inset(0 round '+getComputedStyle(node).borderRadius+')':'translateY(0)'
      if(node.animate)node.animate([{[prop]:start},{[prop]:end}],
        {duration:200*(window.Host?.motionScale?.()??1),easing:'cubic-bezier(.05,.7,.1,1)'})
      return
    }
    node.style.setProperty('--drag',String(progress))
  }
  const module=await loadCore('/pair-simd.wasm').catch(()=>loadCore('/pair.wasm'))
  const reader=createReader(module)
  bindPairing(reader.C)
  const host=window.Host
  const capture=liveCamera(host,module,reader,received)
  let active
  async function scan(file,mold,targets){
    const abort=active=new AbortController()
    const {signal}=abort
    function check(){
      if(signal.aborted)throw Error("识别已停止")
    }
    async function pause(){
      await new Promise(resolve=>setTimeout(resolve,0))
      check()
    }
    async function background(input,source){
      let worker
      const result=await new Promise((resolve,reject)=>{
        worker=new ScanWorker()
        signal.onabort=()=>resolve()
        worker.onmessage=({data})=>{
          if(!source || !data?.n){resolve(data);return}
          Promise.resolve().then(()=>{
            check()
            const stripe=source.rows(data.y,data.n)
            worker.postMessage(stripe,[stripe.buffer])
          }).catch(reject)
        }
        const failed=e=>{e.preventDefault();resolve()}
        worker.addEventListener("error",failed)
        worker.addEventListener("messageerror",failed)
        worker.postMessage({module,mold,targets,...input})
      }).catch(()=>undefined).finally(()=>{
        signal.onabort=null
        worker?.terminate()
        source?.close()
      })
      check()
      if(result?.error)throw Error(result.error)
      return result
    }
    try{
      let stream=typeof Worker==="function"
      if(stream && typeof OffscreenCanvas==="function" && typeof createImageBitmap==="function"){
        const blob=await fetch('/'+file,{signal}).then(r=>r.blob()).catch(()=>null)
        check()
        if(blob){
          const result=await background({blob})
          if(result)return result
          stream=result===null
        }
      }
      const image=new Image()
      signal.onabort=()=>{image.src=""}
      image.src='/'+file
      await image.decode().catch(()=>{check();throw Error("读图 · 文件无法解码")})
      check()
      signal.onabort=null
      if(stream){
        const source=imageRows(image)
        const result=await background({width:source.width,height:source.height},source)
        if(result)return result
      }
      return await reader.scan(imageRows(image),mold,targets,pause)
    }finally{active=null}
  }
  function cancel(){active?.abort()}
  return {...reader,scan,cancel,capture,host,projects,inbox:photoInbox(),exportFiles,watchTheme,previewCatalog,readCatalog,
    readCabinet:adapters.readCabinet??readCabinet,
    compileCatalog(data){return compileCatalog(data,defaults.t_mold_spec[0])},
    watchNotice(onNotice){window.notifyUser=onNotice},
    async openDatabase(initial){
      const {project,room,voltage_level}=projects[0]
      Object.assign(initial.draft,{project,room,voltage_level})
      const store=await openStore(host,initial,defaults)
      this.ports=createPorts(store,adapters)
      return store
    }}
}

function liveCamera(host,module,reader,received){
  let source=null
  function remember(event){
    source=event.target.closest('[data-go]')
    setTimeout(()=>{source=null},0)
  }
  function origin(button){
    const rect=button?.getBoundingClientRect()
    if(!rect?.width||!rect.height||rect.right<=0||rect.bottom<=0||
       rect.left>=innerWidth||rect.top>=innerHeight||getComputedStyle(button).visibility!=='visible')return [0,0,0,0]
    return [rect.left/innerWidth,rect.top/innerHeight,rect.right/innerWidth,rect.bottom/innerHeight]
  }
  document.addEventListener('click',remember,true)
  document.addEventListener('touchend',remember,{capture:true,passive:true})
  let current
  window.liveStop=tag=>{
    if(current&&current.tag===tag)current.abort.abort()
  }
  window.received=async(file,tag,id)=>{
    let result
    const active=current?.tag===tag
    if(active){
      window.liveStop(tag)
      if(file&&id!=null)result=current.recent.get(id)??{error:"取景结果已变更"}
      current=null
    }
    if(!active||!file||id==null)return received(file,tag,result)
    let success=false
    try{
      success=await received(file,tag,result)
      return success
    }finally{
      host.liveReviewed?.(tag,success===true)
    }
  }
  return (tag,mold,targets,judge,isDevice)=>{
    current?.abort.abort()
    const abort=new AbortController(),{signal}=abort
    const recent=new Map()
    current={tag,abort,recent}
    let worker,reply,busy=false,lock=null,reference
    let background=typeof Worker==="function"
    const button=source
    source=null
    let bounds=origin(button)
    const resize=()=>{
      const next=origin(button)
      if(next.some((value,i)=>value!==bounds[i]))host.cameraOrigin?.(tag,...next)
      bounds=next
    }
    window.addEventListener('insetschange',resize)
    signal.onabort=()=>{
      window.removeEventListener('insetschange',resize)
      worker?.terminate()
      reply?.()
    }
    function retire(event){
      event?.preventDefault()
      worker?.terminate()
      background=false
      reply?.()
    }
    const canPreview=targets&&typeof host.liveDots==="function"
    let previewId
    const pendingDots=new Map()
    let drawing=false
    function show(dots){
      if(signal.aborted||previewId==null)return
      if(!dots.length||typeof requestAnimationFrame!=="function"){
        pendingDots.clear()
        paint(dots)
        return
      }
      for(const dot of dots)pendingDots.set(dot[0],dot)
      if(drawing)return
      drawing=true
      requestAnimationFrame(()=>{
        drawing=false
        if(pendingDots.size)paint([...pendingDots.values()])
        pendingDots.clear()
      })
    }
    function paint(dots){
      if(signal.aborted||previewId==null)return
      const visible=[]
      for(const dot of dots){
        const [i,x,y,r,raw]=dot
        if(dot.length===1)visible.push([i])
        else if(i<0||isDevice?.(raw))visible.push([i,x,y,r])
        else visible.push([i])
      }
      host.liveDots(tag,previewId,JSON.stringify(visible))
    }
    function prepare(){
      if(!background||signal.aborted)return
      worker=new ScanWorker()
      worker.onmessage=({data})=>{
        if(data?.previewId!=null){
          if(data.previewId===previewId)show(data.dots)
        }else if(reply)reply(data)
        else retire()
      }
      worker.onerror=worker.onmessageerror=retire
      worker.postMessage({prepare:true,module,targets})
    }
    function submit(gray,width,height,lock,focal,motion){
      return new Promise(resolve=>{
        reply=resolve
        worker.postMessage({gray,width,height,mold,targets,lock,focal,motion,previewId},[gray.buffer])
      }).catch(()=>null).finally(()=>{reply=null})
    }
    async function pause(){
      await new Promise(resolve=>setTimeout(resolve,0))
      if(signal.aborted)throw Error("识别已停止")
    }
    window.liveFrame=async (request,id,width,height,matches=[],focal=0,motion=null)=>{
      if(request!==tag||signal.aborted||busy)return
      busy=true
      try{
        const bytes=await fetch('/live/'+id,{signal}).then(r=>r.arrayBuffer())
        if(signal.aborted)return
        const gray=new Uint8Array(bytes)
        const basis=lock&&{...lock,matches,detached:lock.detached||matches===null}
        // A retained tray transform can span a weak frame. A gyro delta
        // only applies to its specific immediately preceding image.
        const rotation=reference!=null&&motion?.from===reference?motion.axes??motion.matrix:null
        reference=undefined
        if(canPreview)previewId=id
        let result=background?await submit(gray,width,height,basis,focal,rotation):
          await reader.scanLive(gray,width,height,mold,targets,pause,tag,basis,focal,rotation,canPreview?show:undefined)
        if(signal.aborted)return
        if(!result){
          worker?.terminate()
          background=false
          // The transferred image is gone. Treat it as an unobserved frame
          // and use the foreground decoder for subsequent images.
          matches=[]
          result={rc:-1,mask:0,corners:[]}
        }
        if(result.error)throw Error(result.error)
        const decision=judge(result,width,height,matches)
        const {points,action,caption="",scanned=-1}=decision
        lock=targets?decision.lock:result.potential?{guide:result.potential}:
          points.length&&action==="next"?{point:result.point}:null
        if(lock&&(targets?action==="ready"&&result.rc===1:action==="next"))reference=id
        if(decision.clear||action==="hold")recent.clear()
        // A tap can race with the next preview callback. Keep results by
        // frame ID until the host returns the exact archived frame.
        if(action==="done"||action==="ready"||action==="swap"){
          recent.set(id,decision.snapshot??result)
          if(recent.size>2)recent.delete(recent.keys().next().value)
        }
        host.liveResult(tag,id,JSON.stringify(points),action,caption,scanned)
      }catch{
        if(!signal.aborted)host.liveResult(tag,id,"[]","stop","",-1)
      }finally{pendingDots.clear();previewId=undefined;busy=false}
    }
    const slots=targets?.reduce((mask,{j})=>mask|(1<<j),0)??0
    const face=mold.face==="back"?2:mold.face==="front"?1:0
    host.capture(!targets,tag,slots|(face<<29),...bounds)
    // Let camera startup and worker initialization overlap. Worker messages
    // arrive in order, so even an immediate frame follows preparation.
    Promise.resolve().then(prepare).catch(()=>retire())
  }
}

function watchTheme(onChange) {
  const scheme=window.matchMedia('(prefers-color-scheme: dark)')
  onChange(scheme.matches)
  scheme.addEventListener('change',event=>onChange(event.matches))
}

// SQLite owns all business data. If the initial commit fails, keep only
// the incoming private filename and request token until the next commit.
function photoInbox(){
  const prefix="photo:"
  const entries=new Map(Object.keys(localStorage).filter(k=>k.startsWith(prefix))
    .map(k=>[k.slice(prefix.length),localStorage.getItem(k)]))
  return {entries,
    hold(file,tag){
      entries.set(file,tag)
      // Keep an in-memory export path if the device is out of space.
      try{localStorage.setItem(prefix+file,tag)}catch{return false}
      return true
    },
    accepted(){
      for(const file of entries.keys())localStorage.removeItem(prefix+file)
      entries.clear()
    }
  }
}
