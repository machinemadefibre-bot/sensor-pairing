import {createReader} from '../domain/scan.js'

self.addEventListener("messageerror",()=>self.postMessage(null))
self.onmessage=({data:{module}})=>{
  const reader=createReader(module)
  self.onmessage=({data})=>scan(reader,data)
  self.postMessage({ready:true})
}
function scan({C,setMarkers,readSlots},{mold,targets,width,left,first,rows,matrix,volume}){
  setMarkers(mold)
  const p=C.slot_begin(width,rows.length/width,left,first)
  if(!p)throw Error("图像内存不足")
  try{
    new Uint8Array(C.memory.buffer,p,rows.length).set(rows)
    new Float64Array(C.memory.buffer,C.slot_matrix(),9).set(matrix)
    new Float64Array(C.memory.buffer,C.slot_volume(),55).set(volume)
    self.postMessage(readSlots(mold,targets))
  }finally{C.release_photo()}
}
