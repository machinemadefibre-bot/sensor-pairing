import {createReader,volumeLength} from '../domain/scan.js'

self.addEventListener("messageerror",()=>self.postMessage(null))
self.onmessage=({data:{module}})=>{
  const reader=createReader(module)
  self.onmessage=({data})=>scan(reader,data)
  self.postMessage({ready:true})
}
function scan({C,setMarkers,readSlots,put},{mold,targets,width,left,first,rows,matrix,volume,check}){
  setMarkers(mold)
  const p=check?C.vision_wrk_prepare_frame_bor_px(width,rows.length/width):C.slot_wrk_prepare_region_bor_px(width,rows.length/width,left,first)
  if(!p)throw Error("图像内存不足")
  try{
    new Uint8Array(C.memory.buffer,p,rows.length).set(rows)
    if(check){
      new Float64Array(C.memory.buffer,C.volume_wrk_get_slotLayout_bor(),8).set(check.points)
      const ok=put(check.id)&&C.tray_wrk_validate_projection(check.version)
      self.postMessage(ok?new Float64Array(C.memory.buffer,C.volume_wrk_get_slotLayout_bor()+64,4).slice():null)
      return
    }
    new Float64Array(C.memory.buffer,C.slot_wrk_get_projectionMatrix_bor(),9).set(matrix)
    new Float64Array(C.memory.buffer,C.volume_wrk_get_slotLayout_bor(),volumeLength).set(volume)
    self.postMessage(readSlots(mold,targets))
  }finally{C.vision_wrk_release_photo()}
}
