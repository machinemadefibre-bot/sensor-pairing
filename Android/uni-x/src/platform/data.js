import {pairingCodecs} from "../domain/pairing.js"

// Ownership is synchronous. No JS view survives a Wasm allocation or host callback.
export function withBuffer(C, size, use) {
  const ptr = size <= 0xffffffff && C.external_storage_callerThread_transferred_void_functionPtr_result_allocateBuffer_byte(size) >>> 0
  if (!ptr) throw Error("内存不足")
  try {
    return use(ptr, new Uint8Array(C.memory.buffer,ptr,size))
  } finally {
    C.external_storage_callerThread_x_void_function_x_deallocateBuffer_x(ptr)
  }
}

export function decodeText(C, ptr, size) {
  return pairingCodecs().decoder.decode(new Uint8Array(C.memory.buffer,ptr >>> 0,size))
}

export function readText(C, ptr) {
  const start = ptr >>> 0
  return decodeText(C,start,new Uint8Array(C.memory.buffer).indexOf(0,start)-start)
}
