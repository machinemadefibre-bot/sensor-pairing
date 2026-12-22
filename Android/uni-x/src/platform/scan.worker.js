import {imageRows} from './image.js'
import {createReader} from '../domain/scan.js'
import {createSlotPool} from './slots.js'

let live
async function scan({module,blob,gray,width,height,mold,targets,lock,focal,motion}){
  if(gray){
    // The camera posts the next frame only after consuming this result.
    // Keep this worker and its slot workers for the full preview session.
    live??=createReader(module,targets ? createSlotPool(module,targets).forkSlots : null)
    return live.scanLive(gray,width,height,mold,targets,undefined,undefined,lock,focal,motion)
  }
  if(blob){
    if(typeof createImageBitmap!=="function" || typeof OffscreenCanvas!=="function")return null
    const pool=targets ? createSlotPool(module,targets) : null
    try{
      const reader=createReader(module,pool?.forkSlots)
      const image=await createImageBitmap(blob).catch(()=>null)
      return image ? await reader.scan(imageRows(image),mold,targets) : null
    }finally{pool?.close()}
  }
  // If only the page can draw the photo, request one transferable stripe at a time.
  const rows=(y,n)=>new Promise(resolve=>{
    self.onmessage=e=>resolve(e.data)
    self.postMessage({y,n})
  })
  return createReader(module).scan({width,height,rows},mold,targets)
}

self.addEventListener('messageerror',()=>self.postMessage(null))
self.onmessage=event=>scan(event.data).then(data=>self.postMessage(data),
  error=>self.postMessage({error:error.message}))
