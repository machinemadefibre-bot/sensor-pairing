import {createReaderRuntime} from '../domain/scan.js'

// Use a package-local path. Default to the scalar build. The host supplies
// synchronous randomFill(bytes) and UTF-8 codecs when browser APIs are absent.
export async function createWechatReader(path="pair.wasm",{runtime=WXWebAssembly,randomFill,codecs}={}){
  const reactor=createReaderRuntime(randomFill)
  const result=await runtime.instantiate(path,reactor.imports)
  return reactor.initialize(result.instance??result,codecs)
}
