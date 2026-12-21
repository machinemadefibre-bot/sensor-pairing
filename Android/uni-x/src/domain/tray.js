// A live session owns its observations. Only an accepted snapshot is copied
// to a draft. Positions in the session are in tray mm, never stale pixels.
function inverse([a,b,c,d,e,f,g,h,i]){
  // A homography and its nonzero multiples give the same projection.
  return [e*i-f*h,c*h-b*i,b*f-c*e,f*g-d*i,a*i-c*g,c*d-a*f,d*h-e*g,b*g-a*h,a*e-b*d]
}
function project(m,[x,y,r]){
  const z=m[6]*x+m[7]*y+m[8]
  const u=(m[0]*x+m[1]*y+m[2])/z,v=(m[3]*x+m[4]*y+m[5])/z
  const radius=Math.abs(r/(z+m[6]*r))*Math.hypot(m[0]-u*m[6],m[3]-v*m[6])
  return Number.isFinite(u+v+radius)&&radius>0?[u,v,radius]:null
}
function markers(frame){
  const points=[]
  for(let k=0;k<4;k++)if(frame.mask&(1<<k)){
    const p=frame.corners[points.length]
    if(p)points.push([...p,true,-k-1,true])
  }
  return points
}

export function liveTray(targets,first,identify,accept){
  const devices=new Map(),corners=new Map()
  let basis,identity,lock,gap=false,changed=!first,scanned=0
  return (frame,width,height,matches=[])=>{
    const {rc,tracked,matrix,cabinetId,cabinetVersion}=frame
    const reject=caption=>({points:[],action:"next",caption,clear:true,scanned})
    // A weak frame may bridge a short gap only while the camera keeps a
    // real patch from a known slot or marker in continuous view.
    const visible=matches.some(([i])=>i<0?corners.has(i):devices.get(i)?.world)
    const linked=lock&&(!gap||visible)
    if(rc===-1){
      if(!visible)lock=null
      else if(lock?.guides)lock={...lock,guides:undefined}
      gap=true
      // Before localization the visible corners are only a preview.
      return {lock,points:markers(frame),action:"track",scanned:basis?scanned:frame.mask<<13,
        caption:basis||!frame.mask?"":"需至少三个角"}
    }
    lock=null
    gap=false
    if(tracked&&(!linked||rc!==1))return reject("")
    // A tracked frame can only extend a prior direct localization in this
    // same session. Keep the direct observation for downstream validation.
    if(basis&&(cabinetId!==basis.cabinetId||cabinetVersion!==basis.cabinetVersion)&&rc===1)
      return reject("柜门信息不一致")
    const fixed=tracked?basis:frame
    const {key,label,error}=identify(fixed)
    if(error)return reject(error.replace("定位失败 · ",""))
    if(identity&&key!==identity)return reject("柜门信息不一致")
    if(!matrix||matrix.length!==9||!matrix.every(Number.isFinite))return reject("")
    identity=key
    if(!tracked)basis={rc,mask:frame.mask,corners:frame.corners,cabinetId,cabinetVersion}
    const unmap=inverse(matrix)
    const points=markers(frame)
    const measured=new Map()
    for(const p of points){
      const world=project(unmap,p)
      if(world)corners.set(p[4],world)
      measured.set(p[4],p)
    }
    for(const [i,world] of corners)if(!measured.has(i))show(i,world)
    function show(i,world){
      const p=project(matrix,world)
      if(p&&p[0]>=0&&p[1]>=0&&p[0]<width&&p[1]<height)points.push([...p,true,i,false])
    }
    const seen=[],guides=[]
    for(const {i,j} of targets){
      const p=frame.batch.find(v=>v.i===i)
      if(!p)continue
      const {raw,multiple,point}=p
      const world=point&&project(unmap,point)
      if(multiple)seen.push({i,j,raw:"",multiple})
      else if(raw&&world){
        const item={i,j,raw,multiple:0}
        if(accept(i,raw)){
          item.world=world
          measured.set(i,point)
        }
        seen.push(item)
      }else if(!raw&&p.potential&&changed&&!devices.has(i)){
        // A crop request lasts for the next registered frame only. It has
        // no identity and never enters measured, devices or the snapshot.
        const [x,y,r]=p.potential
        const center=project(unmap,p.potential),edge=project(unmap,[x+r,y,r])
        if(center&&edge)guides[j]=[center[0],center[1],edge[0],edge[1]]
      }
    }
    // Before the tray has changed, even a valid reused position may still
    // belong to pass one. Never carry those candidates into a detected swap.
    if(!changed&&seen.some(p=>p.world&&first[p.j]&&first[p.j]!==p.raw)){
      devices.clear()
      changed=true
    }
    for(const p of seen){
      const old=devices.get(p.i)
      if(old?.multiple===1)continue
      if(p.multiple===1||(old?.world&&p.raw&&p.raw!==old.raw)){
        devices.set(p.i,{i:p.i,raw:"",multiple:1})
      }else if(!old?.world||(p.world&&!tracked))devices.set(p.i,p)
    }
    const anchors=[],batch=[]
    let complete=true
    // Physical slots 0..12 include GW. Corner IDs -1..-4 map to bits
    // 13..16. Rebuild from accepted observations so conflicts can unlight.
    scanned=0
    for(const i of corners.keys())scanned|=1<<(12-i)
    for(const {i} of targets){
      const p=devices.get(i)
      if(p?.world){
        scanned|=1<<p.j
        const point=measured.get(i)
        if(point)points.push([...point,true,i,true])
        else show(i,p.world)
        anchors.push({i,j:p.j,raw:p.raw,world:p.world})
      }else if(i||p)complete=false
      batch.push({i,raw:p?.raw||"",multiple:p?.multiple||0})
    }
    const action=!changed?"swap":complete?"done":"ready"
    lock={matrix,cabinetId,cabinetVersion,anchors}
    if(guides.length)lock.guides=guides
    return {action,caption:label,points,lock,scanned,
      snapshot:{...basis,batch,sharp:frame.sharp,size:frame.size}}
  }
}
