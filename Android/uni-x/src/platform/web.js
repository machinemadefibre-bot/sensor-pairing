import {createPorts} from '../contracts/ports.js'
import {openStore} from '../storage/index.js'
import defaults from '../domain/defaults.json'
import projects from '../domain/projects.json'
import {compileCatalog,previewCatalog} from '../domain/catalog.js'
import {readCatalog,readCabinet} from '../contracts/catalog.js'
import {exportFiles} from './export.js'
import {createReader,imageRows} from '../domain/scan.js'
import ScanWorker from './scan.worker.js?worker&inline'

async function loadCore(path){
  const response=await fetch(path)
  return WebAssembly.compile(await response.arrayBuffer())
}

export async function connect(received,importList,back,adapters={}){
  window.importList=importList
  window.back=back
  const module=await loadCore('/pair-simd.wasm').catch(()=>loadCore('/pair.wasm'))
  const reader=createReader(module)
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
  let current
  window.liveStop=tag=>{
    if(current&&current.tag===tag)current.abort.abort()
  }
  window.received=(file,tag,id)=>{
    let result
    if(current&&current.tag===tag){
      window.liveStop(tag)
      if(file&&id!=null)result=current.recent.get(id)??{error:"取景结果已变更"}
      current=null
    }
    return received(file,tag,result)
  }
  return (tag,mold,targets,judge)=>{
    current?.abort.abort()
    const abort=new AbortController(),{signal}=abort
    const recent=new Map()
    current={tag,abort,recent}
    let worker,reply,busy=false,lock=null,reference
    let background=typeof Worker==="function"
    signal.onabort=()=>{
      worker?.terminate()
      reply?.()
    }
    function submit(gray,width,height,lock,focal,motion){
      return new Promise(resolve=>{
        reply=resolve
        const source=worker?{}:{module}
        if(!worker){
          worker=new ScanWorker()
          worker.onmessage=e=>reply(e.data)
          worker.onerror=worker.onmessageerror=e=>{e.preventDefault();reply()}
        }
        worker.postMessage({...source,gray,width,height,mold,targets,lock,focal,motion},[gray.buffer])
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
        const basis=lock&&{...lock,matches}
        // A retained tray transform can span a weak frame. A gyro delta
        // only applies to its specific immediately preceding image.
        const rotation=reference!=null&&motion?.from===reference?motion.matrix:null
        reference=undefined
        const result=background?await submit(gray,width,height,basis,focal,rotation):
          await reader.scanLive(gray,width,height,mold,targets,pause,tag,basis,focal,rotation)
        if(signal.aborted)return
        if(!result){
          worker?.terminate()
          background=false
          lock=null
          host.liveResult(tag,id,"[]",targets?"track":"next","",-1)
          return
        }
        if(result.error)throw Error(result.error)
        const decision=judge(result,width,height,matches)
        const {points,action,caption="",scanned=-1}=decision
        lock=targets?decision.lock:result.potential?{guide:result.potential}:
          points.length&&action==="next"?{point:result.point}:null
        if(lock&&(targets?action==="ready"&&result.rc===1:action==="next"))reference=id
        if(decision.clear)recent.clear()
        // A tap can race with the next preview callback. Keep results by
        // frame ID until the host returns the exact archived frame.
        if(action==="done"||action==="ready"||action==="swap"){
          recent.set(id,decision.snapshot??result)
          if(recent.size>2)recent.delete(recent.keys().next().value)
        }
        host.liveResult(tag,id,JSON.stringify(points),action,caption,scanned)
      }catch{
        if(!signal.aborted)host.liveResult(tag,id,"[]","stop","",-1)
      }finally{busy=false}
    }
    const slots=targets?.reduce((mask,{j})=>mask|(1<<j),0)??0
    host.capture(!targets,tag,slots)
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
