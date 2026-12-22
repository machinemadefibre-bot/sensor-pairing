import assert from 'node:assert/strict'
import fs from 'node:fs'
import {randomFillSync} from 'node:crypto'

const wasm=WebAssembly
const codecs={
  encoder:new TextEncoder(),
  decoder:new TextDecoder('utf-8',{ignoreBOM:true}),
  qrDecoder:new TextDecoder(),
  markerDecoder:new TextDecoder('utf-8',{fatal:true,ignoreBOM:true})
}
const spec=JSON.parse(fs.readFileSync('uni-x/src/domain/defaults.json')).t_mold_spec[0]
const mold={corners:Object.values(spec.corner_tags_json),roi:Object.values(spec.slot_roi_json)}
const image=fs.readFileSync(process.argv[2]||'out/tray/single.gray')
const width=image.readUInt32LE(0),height=image.readUInt32LE(4),gray=image.subarray(8)
const rgba=Uint8Array.from({length:gray.length*4},(_,i)=>i%4===3?255:gray[i>>2])

for(const key of ['WebAssembly','TextEncoder','TextDecoder','crypto'])delete globalThis[key]
const {createWechatReader}=await import('../../uni-x/src/platform/wechat.js')
const {bindReader}=await import('../../uni-x/src/domain/scan.js')
const {bindPairing,markerVersion,fillRandom}=await import('../../uni-x/src/domain/pairing.js')
let instance,calls=0
globalThis.WXWebAssembly={
  async instantiate(path,imports){
    assert.equal(path,'pair.wasm')
    instance=(await wasm.instantiate(fs.readFileSync('assets/'+path),imports)).instance
    return instance
  }
}
function randomFill(bytes){calls++;randomFillSync(bytes)}
const reader=await createWechatReader(undefined,{codecs,randomFill})
assert.equal(calls,1)
assert.equal(bindReader(instance,codecs).C,reader.C)
assert.equal(bindReader(instance.exports,codecs).C,reader.C)
assert.equal(calls,1)
bindPairing(reader.C,codecs,randomFill)
assert.equal(markerVersion('V1:TL:AH01'),1)
fillRandom(new Uint8Array(8))
assert.equal(calls,2)
const direct=await reader.scanLive(gray,width,height,mold,null)
assert.equal(direct.raw,'V1:TL:AH01')
let closed=0
const stripes=await reader.scan({width,height,
  async rows(y,n){
    reader.C.memory.grow(1)
    return rgba.subarray(y*width*4,(y+n)*width*4)
  },
  close(){closed++}
},mold,null)
assert.equal(stripes.raw,direct.raw)
assert.equal(closed,1)
assert.equal((await bindReader(instance.exports,codecs).scanLive(gray,width,height,mold,null)).raw,direct.raw)
await assert.rejects(createWechatReader(undefined,{codecs,randomFill:async()=>{}}),/同步/)
console.log('injected scalar reactor, codecs, pairing and stripe memory growth passed')
