// The caller owns the payload strings and opaque session between frames.
// Coordinates and decisions are computed in the same module as tray fitting.
function markers(frame){
  const points=[]
  for(let k=0;k<4;k++)if(frame.mask&(1<<k)){
    const p=frame.corners[points.length]
    if(p)points.push([...p,true,-k-1,true])
  }
  return points
}

export function liveTray(C,targets,first,identify,accept){
  const session=new Float64Array(149),raws=[],observed=[],slots=new Map(),corners=new Set()
  function reset(){
    session.fill(0)
    session[3]=first?0:1
    raws.length=observed.length=0
    corners.clear()
    basis=lock=null
  }
  let active=15<<25,optional=0
  for(const {i,j} of targets){
    slots.set(i,j)
    active|=1<<j
    if(i===0)optional|=1<<j
  }
  const address=C.external_liveTray_workerThread_borrowed_double_functionPtr_result_acquireSession_x()
  let data=new Float64Array(C.memory.buffer,address,506)
  let basis,identity,lock
  reset()
  return (frame,width,height,matches=[])=>{
    const {rc,tracked,matrix,cabinetId,cabinetVersion,face}=frame
    const reject=caption=>{
      reset()
      return {points:[],action:"next",caption,clear:true,scanned:0}
    }
    let visible=tracked?frame.matched:0
    for(const [i] of lock?.detached?[]:matches??[]){
      const j=i<0?24-i:slots.get(i)
      if(j!==undefined)visible|=1<<j
    }
    if(data.buffer!==C.memory.buffer)data=new Float64Array(C.memory.buffer,address,506)
    data.set(session)
    const mismatch=basis&&(face!==basis.face||cabinetId!==basis.cabinetId||cabinetVersion!==basis.cabinetVersion)
    const weak=basis&&(rc===-2&&frame.issue===-3||rc===-3)
    const gate=C.external_liveTray_workerThread_x_int_function_result_beginFrame_x(weak?-1:rc,+!!tracked,session[2],visible,+!!mismatch)
    session[0]=data[0];session[1]=data[1]
    if(gate===0||gate===-1&&session[0]){
      // Keep verified payloads and their tray coordinates. Screen tracks and
      // per-frame search guides expire independently of the physical anchors.
      if(lock)lock={...lock,guides:undefined,detached:!!session[1]}
      return {lock,points:markers(frame),action:lock&&!lock.detached?"track":"hold",scanned:basis?session[2]:frame.mask<<25,
        caption:basis||!frame.mask?"":"需至少三个角"}
    }
    lock=null
    if(gate<0)return reject(gate===-2?"托盘信息不一致":"")
    const {key,label,error}=identify(tracked?basis:frame)
    if(error)return reject(error.replace("定位失败 · ",""))
    if(rc!==1)return reject("")
    if(identity&&key!==identity)return reject("托盘信息不一致")
    if(!matrix||matrix.length!==9||!matrix.every(Number.isFinite))return reject("")
    identity=key
    if(!tracked)basis={rc,face,mask:frame.mask,corners:frame.corners,cabinetId,cabinetVersion}

    const points=markers(frame),guides=[],anchors=[],batch=[]
    if(data.buffer!==C.memory.buffer)data=new Float64Array(C.memory.buffer,address,506)
    data.set(matrix,149)
    data.fill(0,158)
    for(const p of points){
      const offset=158+12*(24-p[4])
      data[offset]=4
      data[offset+2]=p[0];data[offset+3]=p[1];data[offset+4]=p[2]
    }
    observed.length=0
    for(const p of frame.batch)observed[slots.get(p.i)]=p
    let different=0
    for(const {i,j} of targets){
      const p=observed[j]
      if(!p)continue
      const offset=158+12*j
      if(p.multiple){data[offset]=2;data[offset+1]=p.multiple;continue}
      const point=p.raw?p.point:p.potential
      if(!point)continue
      data[offset]=p.raw?1:3
      data[offset+2]=point[0];data[offset+3]=point[1];data[offset+4]=point[2]
      if(p.raw){
        if(first?.[j]&&first[j]!==p.raw)different|=1<<j
        data[offset+7]=+(raws[j]!==p.raw)
      }
    }
    // Validation can mutate the pairing state. Call it only for decoded
    // observations whose inverse projection has a finite positive radius.
    const candidates=C.external_liveTray_workerThread_x_unsignedInt_function_result_projectFrame_x()
    let accepted=0
    for(const {i,j} of targets)
      if((candidates&(1<<j))&&accept(i,observed[j].raw))accepted|=1<<j
    if(data.buffer!==C.memory.buffer)data=new Float64Array(C.memory.buffer,address,506)
    const action=C.external_liveTray_workerThread_x_int_function_result_mergeFrame_x(active,optional,accepted,different,+!!tracked,width,height)
    session.set(data.subarray(0,149))
    const scanned=session[2]
    for(let j=25;j<29;j++)if(scanned&(1<<j))corners.add(j)
    for(const j of corners){
      const offset=158+12*j
      if(data[offset+1]===1&&!(frame.mask&(1<<(j-25))))
        points.push([data[offset+2],data[offset+3],data[offset+4],true,24-j,false])
    }
    for(const {i,j} of targets){
      const offset=158+12*j,state=4+5*j
      if(data[offset])raws[j]=data[offset]>0?observed[j].raw:""
      const raw=raws[j]||""
      if(scanned&(1<<j)){
        const visible=data[offset+1]
        if(visible)points.push([data[offset+2],data[offset+3],data[offset+4],true,i,visible===2])
        anchors.push({i,j,raw,world:[data[state+2],data[state+3],data[state+4]]})
      }
      if(data[offset+5])guides[j]=Array.from(data.subarray(offset+8,offset+12))
      batch.push({i,raw,multiple:data[state+1]})
    }
    if(action!==1){
      lock={matrix,face,cabinetId,cabinetVersion,anchors}
      if(guides.length)lock.guides=guides
    }
    return {action:["","swap","ready","done"][action],caption:label,points,lock,scanned,
      snapshot:{...basis,batch,sharp:frame.sharp,size:frame.size}}
  }
}
