import {imageRows} from './image.js'
import {createReader} from '../domain/scan.js'
import {createSlotPool} from './slots.js'

let live
function prepare({module,targets}){
  live??=createReader(module,targets ? createSlotPool(module,targets).forkSlots : null)
}
async function scan({module,blob,gray,width,height,mold,targets,lock,focal,motion,previewId}){
  if(gray){
    prepare({module,targets})
    const preview=previewId==null?undefined:dots=>self.postMessage({previewId,dots})
    return live.scanLive(gray,width,height,mold,targets,undefined,undefined,lock,focal,motion,preview)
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
self.onmessage=event=>{
  if(event.data.prepare)return prepare(event.data)
  scan(event.data).then(data=>self.postMessage(data),
    error=>self.postMessage({error:error.message}))
}
