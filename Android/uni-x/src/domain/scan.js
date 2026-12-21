export function imageRows(image){
  const width=image.naturalWidth||image.width,height=image.naturalHeight||image.height
  const canvas=typeof OffscreenCanvas==="function" ? new OffscreenCanvas(width,128) : document.createElement("canvas")
  canvas.width=width;canvas.height=128
  const ctx=canvas.getContext("2d",{willReadFrequently:true})
  return {width,height,
    rows(y,n){
      if(!ctx)throw Error("图像缓冲不可用")
      ctx.drawImage(image,0,y,width,n,0,0,width,n)
      return ctx.getImageData(0,0,width,n).data
    },
    close(){
      canvas.width=canvas.height=0
      image.close?.()
    }
  }
}

export function createReader(module,forkSlots) {
  const C = new WebAssembly.Instance(module, {
    wasi_snapshot_preview1:{random_get(p,n){
      crypto.getRandomValues(new Uint8Array(C.memory.buffer,p,n))
      return 0
    }}
  }).exports
  C._initialize()
  const codec=new TextDecoder()
  const markerCodec=new TextDecoder("utf-8",{fatal:true,ignoreBOM:true})
  const encode=new TextEncoder()

  function read(p,decoder=codec){
    if(!p)return ""
    const mem=new Uint8Array(C.memory.buffer)
    return decoder.decode(mem.subarray(p,mem.indexOf(0,p)))
  }
  function put(text){
    const bytes=encode.encode(text)
    if(bytes.length>=C.input_size() || text.includes("\0"))return false
    const mem=new Uint8Array(C.memory.buffer,C.input(),bytes.length+1)
    mem.set(bytes)
    mem[bytes.length]=0
    return true
  }

  function setMarkers(mold){
    for(const [i,p] of mold.corners.entries())
      if(!put(p.tag)||!C.set_marker(i,p.x,p.y))throw Error("模具角标设置错误")
  }

  function coordinates(p){
    return p ? Array.from(new Float64Array(C.memory.buffer,p,3)) : null
  }

  function symbol(ptr,slot,guide,decoder=codec){
    // The normal full read always runs first. A hint can only request
    // another decode of the current pixels after an unambiguous miss.
    if(guide)ptr=C.retry_region(slot,...guide)||ptr
    const result={raw:read(ptr,decoder),multiple:C.multiple(),point:coordinates(C.detected(-1))}
    const candidate=!result.raw&&!result.multiple&&C.potential?.()
    if(candidate)result.potential=coordinates(candidate)
    return result
  }

  function setMotion(rotation,matrix,anchors=[]){
    const address=C.external_motion_workerThread_borrowed_double_functionPtr_result_acquireProjection_x()
    const view=new Float64Array(C.memory.buffer,address,57)
    view.set(rotation)
    if(matrix)view.set(matrix,9)
    for(const [a,index] of anchors)view.set(a.world,18+3*index)
  }

  function readSlot(mold,{i,j,guide,projection}){
    const r=mold.roi[j]
    const ptr=C.read_slot(j,r.x,r.y,r.width,r.height)
    if(!ptr)throw Error("图像内存不足")
    if(projection)setMotion(projection.rotation,projection.matrix)
    return {i,...symbol(ptr,j,guide)}
  }

  function setVolume(mold,width,height,focal=0){
    const geometry=new Float64Array(C.memory.buffer,C.slot_volume(),55)
    geometry.fill(0)
    geometry.set([width,height,focal])
    mold.roi.forEach(({x,y,width,height},i)=>geometry.set([x,y,width,height],3+4*i))
  }

  function readSlots(mold,targets){
    return targets.map(target=>readSlot(mold,target))
  }

  async function load(source,pause){
    const {width,height,gray}=source
    if(gray){
      if(gray.length!==width*height)throw Error("图像读取失败")
      const p=C.frame(width,height)
      if(!p)throw Error("图像内存不足")
      new Uint8Array(C.memory.buffer,p,gray.length).set(gray)
      return
    }
    const p=C.photo(width,height)
    if(!p)throw Error("图像内存不足")
    const buf=new Uint8Array(C.memory.buffer,p,width*128*4)
    for(let y=0;y<height;y+=128){
      if(pause)await pause()
      const n=Math.min(128,height-y)
      buf.set(await source.rows(y,n))
      if(!C.push_rows(n))throw Error("图像读取失败")
    }
  }

  async function scan(source,mold,targets,pause,lock,rotation){
    const {width,height}=source
    const size=width+" × "+height
    async function runSteps(step){
      for(let pass=0;;pass++){
        await pause()
        const rc=step(pass)
        if(rc)return rc
      }
    }
    try{
      try{
        setMarkers(mold)
        await load(source,pause)
      }finally{source.close?.()}
      if(!targets){
        const ptr=pause ? (await runSteps(C.single_step)>0 ? C.single_result() : 0) : C.single()
        if(!ptr)throw Error("图像缓冲不足")
        if(pause)await pause()
        const [x,y,r]=lock?.guide??(rotation&&lock?.point)??[]
        if(rotation&&r)setMotion(rotation)
        return {...symbol(ptr,-1,r&&[x,y,x+r,y],markerCodec),size}
      }
      setVolume(mold,width,height,source.focal)
      const anchors=lock?.anchors??[]
      const hints=new Map()
      for(const a of anchors){
        // Repeated IDs are legal. Only a physical camera track may
        // distinguish them, never the payload alone.
        if(anchors.some(b=>a!==b&&a.raw===b.raw))continue
        if(put(a.raw)&&C.slot_hint(hints.size))hints.set(a,hints.size)
      }
      if(rotation)setMotion(rotation,lock.matrix,hints)
      const sharp=C.focus()
      let rc=pause ? await runSteps(C.locate_step) : C.locate()
      const mask=C.corner_mask(),observations=mold.corners.map((_,i)=>coordinates(C.detected(i)))
      const corners=observations.filter(Boolean)
      let tracked=false,matrix
      if(rc===-1&&lock){
        if(mask&&(read(C.observed_cabinet(),markerCodec)!==lock.cabinetId||C.observed_version()!==lock.cabinetVersion))
          return {sharp,rc:-2,batch:[],corners,size,mask,issue:-4}
        const tracks=new Map((lock.matches??[]).map(([i,x,y])=>[i,[x,y]]))
        const pairs=[]
        mold.corners.forEach(({x,y},i)=>{
          const hit=observations[i]??tracks.get(-1-i)
          if(hit)pairs.push({world:[x,y,Math.SQRT1_2*10],point:hit,corner:true})
        })
        for(const a of anchors){
          const p=hints.has(a)&&C.slot_match(hints.get(a))
          const hit=coordinates(p)??tracks.get(a.i)
          if(hit)pairs.push({world:a.world,point:hit})
        }
        const fitted=continueTray(lock.matrix,pairs)
        if(fitted){
          new Float64Array(C.memory.buffer,C.slot_matrix(),9).set(fitted)
          if(C.slot_resume()){tracked=true;rc=1}
        }
      }
      const cabinetId=tracked?lock.cabinetId:read(C.cabinet_id(),markerCodec)
      const cabinetVersion=tracked?lock.cabinetVersion:C.cabinet_version()
      if(rc===1&&source.gray)matrix=Array.from(new Float64Array(C.memory.buffer,C.slot_matrix(),9))
      let batch=[]
      if(rc===1){
        if(lock?.guides&&cabinetId===lock.cabinetId&&cabinetVersion===lock.cabinetVersion){
          const projection=rotation&&{rotation,matrix:lock.matrix}
          targets=targets.map(t=>lock.guides[t.j]?{...t,guide:lock.guides[t.j],projection}:t)
        }
        if(pause){
          for(const target of targets){
            await pause()
            batch.push(readSlot(mold,target))
          }
        }else{
          const parallel=forkSlots && await forkSlots(module,C,mold,targets,readSlots).catch(()=>null)
          batch=parallel??readSlots(mold,targets)
        }
      }
      if(pause)await pause()
      return {sharp,rc,batch,corners,size,matrix,tracked,mask,issue:C.corner_issue(),cabinetId,cabinetVersion}
    }finally{C.release_photo()}
  }

  function scanLive(gray,width,height,mold,targets,pause,tag,lock,focal,motion){
    const rotation=lock&&motion?.length===9&&motion.every(Number.isFinite)?motion:null
    return scan({gray,width,height,focal},mold,targets,pause,lock,rotation)
  }
  return {C,read,put,scan,scanLive,setVolume,setMarkers,readSlots}
}

/* The most recent reliable tray transform supplies coordinates, never
   correspondences. Only freshly decoded identities and camera-verified
   patches vote. Fit motion in image space to preserve existing perspective. */
function continueTray(matrix,pairs){
  function project(x,y){
    const z=matrix[6]*x+matrix[7]*y+matrix[8]
    return [(matrix[0]*x+matrix[1]*y+matrix[2])/z,(matrix[3]*x+matrix[4]*y+matrix[5])/z]
  }
  const points=pairs.map(({world:[x,y,r],point:[u,v],corner})=>{
    const [a,b]=project(x,y),[c,d]=project(x+r,y)
    return {a,b,u,v,corner,r:Math.hypot(a-c,b-d)}
  })
  // A similarity has two free coordinates per point. Two matches alone
  // can always be fit exactly, including a swapped pair.
  function fit(set){
    let a=0,b=0,u=0,v=0
    for(const p of set){a+=p.a;b+=p.b;u+=p.u;v+=p.v}
    a/=set.length;b/=set.length;u/=set.length;v/=set.length
    let dot=0,cross=0,norm=0
    for(const p of set){
      const x=p.a-a,y=p.b-b
      dot+=x*(p.u-u)+y*(p.v-v)
      cross+=x*(p.v-v)-y*(p.u-u)
      norm+=x*x+y*y
    }
    const c=dot/norm,s=cross/norm
    return {c,s,x:u-c*a+s*b,y:v-s*a-c*b}
  }
  function agrees({c,s,x,y},p){
    return Math.hypot(c*p.a-s*p.b+x-p.u,s*p.a+c*p.b+y-p.v)<=1+p.r*Math.hypot(c,s)
  }
  let best=[],ambiguous=false
  for(const p of points)for(const q of points){
    if(p===q)continue
    const dx=q.a-p.a,dy=q.b-p.b
    const motion=fit([p,q])
    const set=points.filter(t=>agrees(motion,t))
    if(set.length<3||set.length<best.length||set.length*2<=points.length)continue
    if(points.some(t=>t.corner&&!set.includes(t)))continue
    // Require a third observation outside the uncertainty strip of the
    // baseline. An almost straight row cannot distinguish a turned tray.
    if(!set.some(t=>Math.abs(dx*(t.b-p.b)-dy*(t.a-p.a))>
      Math.hypot(dx,dy)*(t.r+Math.max(p.r,q.r))))continue
    if(set.length>best.length){best=set;ambiguous=false}
    else if(set.some(t=>!best.includes(t)))ambiguous=true
  }
  if(!best.length||ambiguous)return null
  const motion=fit(best)
  if(!best.every(p=>agrees(motion,p)))return null
  const {c,s,x,y}=motion,m=matrix.slice()
  for(let j=0;j<3;j++){
    m[j]=c*matrix[j]-s*matrix[j+3]+x*matrix[j+6]
    m[j+3]=s*matrix[j]+c*matrix[j+3]+y*matrix[j+6]
  }
  return m.every(Number.isFinite)?m:null
}
