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

  function point(marker){
    const p=C.detected(marker)
    return p ? Array.from(new Float64Array(C.memory.buffer,p,3)) : null
  }

  function symbol(ptr,decoder=codec){
    return {raw:read(ptr,decoder),multiple:C.multiple(),point:point(-1)}
  }

  function readSlot(mold,{i,j}){
    const r=mold.roi[j]
    const ptr=C.read_slot(j,r.x,r.y,r.width,r.height)
    if(!ptr)throw Error("图像内存不足")
    return {i,...symbol(ptr)}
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

  async function scan(source,mold,targets,pause){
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
        return {...symbol(ptr,markerCodec),size}
      }
      const sharp=C.focus(),rc=pause ? await runSteps(C.locate_step) : C.locate()
      let batch=[]
      if(rc===1){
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
      const corners=mold.corners.map((_,i)=>point(i)).filter(Boolean)
      return {sharp,rc,batch,corners,size,cabinetId:read(C.cabinet_id(),markerCodec),
        cabinetVersion:C.cabinet_version(),mask:C.corner_mask(),issue:C.corner_issue()}
    }finally{C.release_photo()}
  }

  function scanLive(gray,width,height,mold,targets,pause){
    return scan({gray,width,height},mold,targets,pause)
  }
  return {C,read,put,scan,scanLive,setMarkers,readSlots}
}
