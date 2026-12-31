import {pairingCodecs} from "../domain/pairing.js"

// Ownership is synchronous. No JS view survives a Wasm allocation or host callback.
export function withBuffer(C, size, use) {
  const ptr = size <= 0xffffffff && C.storage_allocate_buffer_give_byte(size) >>> 0
  if (!ptr) throw Error("内存不足")
  try {
    return use(ptr, new Uint8Array(C.memory.buffer,ptr,size))
  } finally {
    C.storage_free_buffer(ptr)
  }
}

export function decodeText(C, ptr, size) {
  return pairingCodecs().decoder.decode(new Uint8Array(C.memory.buffer,ptr >>> 0,size))
}

export function readText(C, ptr) {
  const start = ptr >>> 0
  return decodeText(C,start,new Uint8Array(C.memory.buffer).indexOf(0,start)-start)
}
