import {createReaderRuntime} from '../domain/scan.js'

export async function createWechatReader(path,{runtime=WXWebAssembly,randomFill,codecs,directory=""}={}){
  const prefix=directory && !directory.endsWith("/")?directory+"/":directory
  const paths=path===undefined?[prefix+"pair-simd.wasm",prefix+"pair.wasm"]:[path]
  const errors=[]
  for(const file of paths){
    const reactor=createReaderRuntime(randomFill)
    let result
    try{
      result=await runtime.instantiate(file,reactor.imports)
    }catch(error){
      if(path!==undefined)throw error
      errors.push(error)
      continue
    }
    return reactor.initialize(result.instance??result,codecs)
  }
  const message=paths.map((file,i)=>file+": "+(errors[i]?.message??errors[i]?.errMsg??errors[i])).join("；")
  throw Object.assign(Error(message),{errors})
}
