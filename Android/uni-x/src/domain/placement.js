import {receiverMold} from "./pairing.js"

export function placeReceiver(layout){
  const trays=[]
  for(const face of ["front","back"]){
    const mold=receiverMold(face),back=face==="back"
    const capacity=mold.rows*mold.cols/4
    const groups=new Map()
    layout.forEach((point,index)=>{
      if((point.part==="柔性标签")!==back)return
      if(!groups.has(point.cabinet))groups.set(point.cabinet,[[],[],[],[]])
      const lane=point.phase==="环境温度"?3:"ABCN".indexOf(point.phase)
      groups.get(point.cabinet)[lane].push({...point,i:index+1,face})
    })
    let tray,number=0
    function open(){
      const pass=trays.length
      const cells=Array.from({length:capacity*4},(_,k)=>({
        j:k+1,pass,physical:back?"F"+String(k+1).padStart(2,"0"):"ABCN"[k%4]+(1+Math.floor(k/4))
      }))
      tray={pass,face,mold,cells,used:[0,0,0,0],title:(back?"背面":"正面")+" "+(++number)}
      trays.push(tray)
    }
    for(const group of groups.values()){
      const count=Math.max(...group.map(lane=>lane.length))
      for(let offset=0;offset<count;offset+=capacity){
        if(!tray||offset||group.some((lane,k)=>tray.used[k]+lane.length>capacity))open()
        group.forEach((lane,k)=>{
          for(const point of lane.slice(offset,offset+capacity)){
            const cell=tray.cells[4 * tray.used[k]++ + k]
            Object.assign(cell,point,{slot:(number>1?number+"-":"")+cell.physical})
          }
        })
      }
      if(count>capacity)tray=null
    }
  }
  return trays
}
