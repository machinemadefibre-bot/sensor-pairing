import {volumeLength} from "../domain/scan.js"
import SlotsWorker from './slots.worker.js?worker&inline'

// One outstanding request per Worker. A failed lane retires independently.
async function startLane(module,workers){
  const worker=new SlotsWorker()
  workers.push(worker)
  let reply,failed=false
  function fail(event){
    event.preventDefault()
    failed=true
    reply(null)
  }
  worker.addEventListener("error",fail)
  worker.addEventListener("messageerror",fail)
  worker.onmessage=({data})=>reply(data)
  function send(packet,transfer){
    if(failed)return null
    return new Promise(resolve=>{
      reply=resolve
      worker.postMessage(packet,transfer)
    }).catch(()=>null)
  }
  const ready=await send({module})
  return ready?.ready ? send : null
}

function crop(C,[left,first,right,end]){
  const width=right-left,stride=C.slot_wrk_get_width_px()
  const rows=new Uint8Array(width*(end-first))
  const bytes=new Uint8Array(C.memory.buffer)
  let pos=C.slot_wrk_get_source_bor_px()+stride*first+left
  for(let i=0;i<rows.length;i+=width,pos+=stride)
    rows.set(bytes.subarray(pos,pos+width),i)
  return {width,left,first,rows}
}

export function createSlotPool(module,targets){
  const workers=[]
  const count=Math.min(8,targets?.length||0,navigator.hardwareConcurrency||2)
  const lanes=[]
  if(typeof Worker==="function")
    for(let n=1;n<count;n++)lanes.push(startLane(module,workers).catch(()=>null))

  let checking
  async function project(mold,width,rows,check){
    const send=await lanes[0]
    if(!send)return null
    checking={send,done:send({mold,width,rows,check})}
    try{return await checking.done}
    finally{checking=null}
  }
  async function forkSlots(module,C,mold,targets,readSlots,verify,report){
    const available=(await Promise.all(lanes)).filter(Boolean)
    if(!available.length)return null
    const volume=new Float64Array(C.memory.buffer,C.volume_wrk_get_slotLayout_bor(),volumeLength).slice()
    const matrix=new Float64Array(C.memory.buffer,C.slot_wrk_get_projectionMatrix_bor(),9).slice()
    const batch=new Array(targets.length),pending=[],local=[]
    targets.forEach((target,index)=>{
      const r=mold.roi[target.j]
      const p=C.slot_wrk_get_band_bor_px(r.x,r.y,r.width,r.height)
      if(!p){local.push({target,index});return}
      const box=new Uint32Array(C.memory.buffer,p,4).slice()
      pending.push({target,index,box,cost:r.width*r.height})
    })
    // Keep all scales together. Start larger slots first, then let the
    // earliest available lane take the next complete slot.
    pending.sort((a,b)=>a.cost-b.cost)
    async function remote(send){
      if(checking?.send===send)await checking.done
      while(pending.length){
        const job=pending.pop(),{target,index,box}=job
        const part=crop(C,box)
        const data=await send({mold,targets:[target],matrix,volume,...part},[part.rows.buffer])
        const item=data?.[0]
        if(!Array.isArray(data) || data.length!==1 || item?.i!==target.i || typeof item.raw!=="string" ||
           !Number.isInteger(item.multiple)){
          local.push(job)
          return
        }
        batch[index]=item
        report?.(item)
      }
    }
    function here({target,index}){
      batch[index]=readSlots(mold,[target])[0]
      report?.(batch[index])
    }
    async function scanHere(){
      while(local.length || pending.length){
        here(local.pop()||pending.pop())
        // Give completion messages a turn between synchronous WASM calls.
        if(pending.length)await new Promise(resolve=>setTimeout(resolve,0))
      }
    }
    if(!verify&&!local.length)local.push(pending.pop())
    const runs=available.map(remote)
    // Only independent workers can read while this instance still locates.
    // Drain every in-flight job before the next image can reuse a lane.
    const workersDone=Promise.allSettled(runs)
    let verified=!verify,results
    try{
      if(verify)verified=await verify(matrix,()=>pending.length)
      if(verified)await scanHere()
    }finally{
      pending.length=0
      results=await workersDone
    }
    if(!verified)return null
    if(results.some(result=>result.status==="rejected"))return null
    local.forEach(here)
    return batch
  }
  forkSlots.overlap=lanes.length>0
  if(lanes.length)forkSlots.project=project
  function close(){workers.forEach(w=>w.terminate())}
  return {forkSlots,close}
}
