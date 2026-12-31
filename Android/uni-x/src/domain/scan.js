export const volumeLength=3+4*25

// A fresh reactor owns its imports. Set memory before _initialize calls
// WASI random_get. randomFill synchronously fills the borrowed byte view.
export function createReaderRuntime(randomFill=bytes=>crypto.getRandomValues(bytes)){
  let memory
  const imports={wasi_snapshot_preview1:{random_get(p,n){
    const result=randomFill(new Uint8Array(memory.buffer,p,n))
    if(result?.then)throw TypeError("随机源必须同步填充")
    return 0
  }}}
  function initialize(instance,codecs,module,forkSlots){
    const C=instance.exports??instance
    memory=C.memory
    C._initialize()
    return bindReader(C,codecs,module,forkSlots)
  }
  return {imports,initialize}
}

// Only the browser and its workers construct synchronous WebAssembly instances.
export function createReader(module,forkSlots){
  const runtime=createReaderRuntime()
  return runtime.initialize(new WebAssembly.Instance(module,runtime.imports),undefined,module,forkSlots)
}

// Accept a host-initialized Instance or exports. The host retains ownership.
// The marker decoder rejects malformed UTF-8 and preserves a leading BOM.
export function bindReader(instance,codecs,module,forkSlots){
  const C=instance.exports??instance
  const codec=codecs?.qrDecoder??new TextDecoder()
  const markerCodec=codecs?.markerDecoder??new TextDecoder("utf-8",{fatal:true,ignoreBOM:true})
  const encode=codecs?.encoder??new TextEncoder()

  function read(p,decoder=codec){
    if(!p)return ""
    const mem=new Uint8Array(C.memory.buffer)
    return decoder.decode(mem.subarray(p,mem.indexOf(0,p)))
  }
  function put(text){
    const bytes=encode.encode(text)
    if(bytes.length>=C.pairing_get_inputCapacity_byte() || text.includes("\0"))return false
    const mem=new Uint8Array(C.memory.buffer,C.pairing_get_inputBuffer_bor_byte(),bytes.length+1)
    mem.set(bytes)
    mem[bytes.length]=0
    return true
  }

  function setMarkers(mold){
    for(const [i,p] of mold.corners.entries())
      if(!put(p.tag)||!C.tray_wrk_set_marker(i,p.x,p.y))throw Error("模具角标设置错误")
  }

  function coordinates(p){
    return p ? Array.from(new Float64Array(C.memory.buffer,p,3)) : null
  }

  function symbol(ptr,slot,guide,decoder=codec){
    // The normal full read always runs first. A hint can only request
    // another decode of the current pixels after an unambiguous miss.
    if(guide)ptr=C.assist_wrk_retry_region_bor_byte(slot,...guide)||ptr
    const result={raw:read(ptr,decoder),multiple:C.vision_wrk_get_ambiguityStatus(),point:coordinates(C.vision_wrk_get_detection_bor(-1))}
    const candidate=!result.raw&&!result.multiple&&C.candidate_wrk_get_detection_bor?.()
    if(candidate)result.potential=coordinates(candidate)
    return result
  }

  function setMotion(rotation,matrix,anchors=[]){
    const address=C.motion_wrk_get_projection_bor()
    const view=new Float64Array(C.memory.buffer,address,90)
    view.set(rotation)
    if(matrix)view.set(matrix,9)
    for(const [a,index] of anchors)view.set(a.world,18+3*index)
  }

  function readSlot(mold,{i,j,guide,projection}){
    const r=mold.roi[j]
    const ptr=C.vision_wrk_read_slot_bor_byte(j,r.x,r.y,r.width,r.height)
    if(!ptr)throw Error("图像内存不足")
    if(projection)setMotion(projection.rotation,projection.matrix)
    return {i,...symbol(ptr,j,guide)}
  }

  function setVolume(mold,width,height,focal=0){
    const geometry=new Float64Array(C.memory.buffer,C.volume_wrk_get_slotLayout_bor(),volumeLength)
    geometry.fill(0)
    geometry.set([width,height,focal])
    mold.roi.forEach((r,i)=>{if(r)geometry.set([r.x,r.y,r.width,r.height],3+4*i)})
  }

  function readSlots(mold,targets){
    return targets.map(target=>readSlot(mold,target))
  }

  async function load(source,pause){
    const {width,height,gray}=source
    if(gray){
      if(gray.length!==width*height)throw Error("图像读取失败")
      const p=C.vision_wrk_prepare_frame_bor_px(width,height)
      if(!p)throw Error("图像内存不足")
      new Uint8Array(C.memory.buffer,p,gray.length).set(gray)
      return
    }
    const p=C.vision_wrk_prepare_photoStripe_bor_px(width,height)
    if(!p)throw Error("图像内存不足")
    let buf
    for(let y=0;y<height;y+=128){
      if(pause)await pause()
      const n=Math.min(128,height-y)
      const stripe=await source.rows(y,n)
      if(buf?.buffer!==C.memory.buffer)buf=new Uint8Array(C.memory.buffer,p,width*128*4)
      buf.set(stripe)
      if(!C.vision_wrk_append_photoRow(n))throw Error("图像读取失败")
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
      if(lock?.face!==mold.face&&targets){lock=null;rotation=null}
      try{
        setMarkers(mold)
        await load(source,pause)
      }finally{source.close?.()}
      if(!targets){
        const ptr=pause ? (await runSteps(C.vision_wrk_process_singleCodePass)>0 ? C.vision_wrk_get_singleCode_bor_byte() : 0) : C.vision_wrk_read_singleCode_bor_byte()
        if(!ptr)throw Error("图像缓冲不足")
        if(pause)await pause()
        const [x,y,r]=lock?.guide??(rotation&&lock?.point)??[]
        if(rotation&&r)setMotion(rotation)
        return {...symbol(ptr,-1,r&&[x,y,x+r,y],markerCodec),size}
      }
      setVolume(mold,width,height,source.focal)
      const anchors=lock?.anchors??[]
      const identities=new Map()
      for(const a of anchors)identities.set(a.raw,!identities.has(a.raw))
      const hints=new Map()
      for(const a of anchors){
        // Repeated IDs are legal. Only a physical camera track may
        // distinguish them, never the payload alone.
        if(!identities.get(a.raw))continue
        if(put(a.raw)&&C.tray_wrk_register_slotHint(hints.size))hints.set(a,hints.size)
      }
      if(rotation)setMotion(rotation,lock.matrix,hints)
      const sharp=C.vision_wrk_calculate_focusScore()
      function guided(id,version){
        if(!lock?.guides||id!==lock.cabinetId||version!==lock.cabinetVersion)return targets
        const projection=rotation&&{rotation,matrix:lock.matrix}
        return targets.map(t=>lock.guides[t.j]?{...t,guide:lock.guides[t.j],projection}:t)
      }
      // Tentative points are never inputs to calibration or the tray session.
      function preview(id,version){
        if(!source.preview)return
        if(lock&&(id!==lock.cabinetId||version!==lock.cabinetVersion)){
          source.preview([])
          return
        }
        const dots=[]
        mold.corners.forEach((_,i)=>{
          const p=coordinates(C.vision_wrk_get_detection_bor(i))
          if(p)dots.push([-1-i,...p])
        })
        if(dots.length)source.preview(dots)
        return ({i,raw,multiple,point})=>{
          const previous=anchors.find(a=>a.i===i)
          if(multiple||previous&&raw&&raw!==previous.raw)source.preview([[i]])
          else if(raw&&point)source.preview([[i,...point,raw]])
        }
      }
      let rc,early
      if(!pause&&forkSlots?.overlap&&C.tray_wrk_preview_projection){
        let pass=0,check
        const advance=()=>rc=C.vision_wrk_process_markerPass(pass++)
        // Predictions only seed a conflict search on the current image.
        // Every accepted range must agree with all four measured corners.
        const compare=C.tray_wrk_accept_observation
        const begin=async (id,version,points)=>{
          const result=forkSlots.project(mold,width,source.gray,{id,version,points})
          await Promise.resolve()
          check={id,version,points,result}
        }
        const split=source.gray&&forkSlots.project&&compare
        if(split&&lock?.matches){
          const tracks=new Map(lock.matches.map(([i,x,y])=>[i,[x,y]]))
          const points=mold.corners.flatMap((_,i)=>tracks.get(-1-i)??[])
          if(points.length===8)await begin(lock.cabinetId,lock.cabinetVersion,points)
        }
        while(!advance()&&C.vision_wrk_get_cornerMask_bit()!==15){}
        if(!rc&&C.tray_wrk_preview_projection()){
          const id=read(C.tray_wrk_get_observedCabinet_bor_byte(),markerCodec),version=C.tray_wrk_get_observedVersion()
          const report=preview(id,version)
          if(split&&!check&&pass<=8){
            const points=mold.corners.flatMap((_,i)=>coordinates(C.vision_wrk_get_detection_bor(i)).slice(0,2))
            await begin(id,version,points)
          }
          const verify=async (matrix,hasWork)=>{
            if(check&&pass<=8&&id===check.id&&version===check.version){
              while(pass<8&&!advance()){}
              if(rc)return false
              const distances=await check.result
              if(distances instanceof Float64Array&&distances.length===4&&
                 distances.every((d,i)=>compare(i,check.points[2*i],check.points[2*i+1],d)))pass=12
            }
            while(!advance()){
              if(hasWork())await new Promise(resolve=>setTimeout(resolve,0))
            }
            if(rc!==1||id!==read(C.tray_wrk_get_cabinetIdentifier_bor_byte(),markerCodec)||version!==C.tray_wrk_get_cabinetVersion())return false
            const final=new Float64Array(C.memory.buffer,C.slot_wrk_get_projectionMatrix_bor(),9)
            return matrix.every((value,i)=>Object.is(value,final[i]))
          }
          early=await forkSlots(module,C,mold,guided(id,version),readSlots,verify,report).catch(()=>null)
          if(!early)source.preview?.([])
        }
        while(!rc)advance()
        if(check)await check.result
      }else rc=pause ? await runSteps(C.vision_wrk_process_markerPass) : C.vision_wrk_locate_marker()
      const mask=C.vision_wrk_get_cornerMask_bit(),observations=mold.corners.map((_,i)=>coordinates(C.vision_wrk_get_detection_bor(i)))
      const corners=observations.filter(Boolean)
      let tracked=false,matrix,matched=0
      const issue=C.vision_wrk_get_cornerIssue()
      if(lock&&(rc===-1||rc===-2&&issue===-3)){
        if(mask&&(read(C.tray_wrk_get_observedCabinet_bor_byte(),markerCodec)!==lock.cabinetId||C.tray_wrk_get_observedVersion()!==lock.cabinetVersion))
          return {sharp,rc:-2,batch:[],corners,size,mask,issue:-4}
      }
      if(rc===-1&&lock){
        const tracks=new Map((lock.matches??[]).map(([i,x,y])=>[i,[x,y]]))
        const pairs=[]
        mold.corners.forEach(({x,y},i)=>{
          const hit=observations[i]??tracks.get(-1-i)
          if(hit)pairs.push({world:[x,y,C.tray_wrk_get_markerWidth_mm()/Math.sqrt(8)],point:hit,corner:true})
        })
        for(const a of anchors){
          const p=hints.has(a)&&C.tray_wrk_get_slotMatch_bor(hints.get(a))
          if(p)matched|=1<<a.j
          const hit=coordinates(p)??tracks.get(a.i)
          if(hit)pairs.push({world:a.world,point:hit})
        }
        const fitted=continueTray(C,lock.matrix,pairs)
        if(fitted){
          new Float64Array(C.memory.buffer,C.slot_wrk_get_projectionMatrix_bor(),9).set(fitted)
          if(C.slot_wrk_resume_projection()){tracked=true;rc=1}
        }
      }
      const cabinetId=tracked?lock.cabinetId:read(C.tray_wrk_get_cabinetIdentifier_bor_byte(),markerCodec)
      const cabinetVersion=tracked?lock.cabinetVersion:C.tray_wrk_get_cabinetVersion()
      if(rc===1&&source.gray)matrix=Array.from(new Float64Array(C.memory.buffer,C.slot_wrk_get_projectionMatrix_bor(),9))
      let batch=[]
      if(rc===1){
        targets=guided(cabinetId,cabinetVersion)
        const report=!early&&preview(cabinetId,cabinetVersion)
        if(pause){
          for(const target of targets){
            await pause()
            batch.push(readSlot(mold,target))
            report?.(batch[batch.length-1])
          }
        }else{
          const parallel=early??(forkSlots && await forkSlots(module,C,mold,targets,readSlots,undefined,report).catch(()=>null))
          batch=parallel??readSlots(mold,targets)
        }
      }
      if(pause)await pause()
      return {sharp,rc,batch,corners,size,matrix,face:mold.face,tracked,matched:tracked?matched:0,mask,issue,cabinetId,cabinetVersion}
    }finally{C.vision_wrk_release_photo()}
  }

  function scanLive(gray,width,height,mold,targets,pause,tag,lock,focal,motion,preview){
    // Across a gap only fresh decoded identities can register the old plane.
    if(lock?.detached){
      lock={...lock,matches:undefined,guides:undefined}
      motion=null
    }
    const rotation=lock&&motion?.every(Number.isFinite)?relativeRotation(C,motion,width,height,focal):null
    return scan({gray,width,height,focal,preview},mold,targets,pause,lock,rotation)
  }
  return {C,read,put,scan,scanLive,setVolume,setMarkers,readSlots}
}

// Older callers already supply K R K^-1. The camera supplies two poses.
function relativeRotation(C,motion,width,height,focal){
  if(motion.length===9)return motion
  if(motion.length!==18||!(focal>0))return null
  const address=C.registration_wrk_get_observation_bor()
  const data=new Float64Array(C.memory.buffer,address,18)
  data.set(motion)
  return C.registration_wrk_compose_rotation(width,height,focal)
    ?Array.from(data.subarray(0,9)):null
}

function continueTray(C,matrix,pairs){
  const address=C.registration_wrk_get_observation_bor()
  const data=new Float64Array(C.memory.buffer,address,149)
  data.set(matrix)
  let markers=0,offset=9
  for(const {world:[x,y,r],point:[u,v],corner} of pairs){
    if(corner)markers|=1<<((offset-9)/5)
    data[offset++]=x;data[offset++]=y;data[offset++]=r
    data[offset++]=u;data[offset++]=v
  }
  return C.registration_wrk_continue_tray(pairs.length,markers)
    ?data.subarray(0,9):null
}
