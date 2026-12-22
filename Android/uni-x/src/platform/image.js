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
