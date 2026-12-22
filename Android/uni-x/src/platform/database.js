async function sqlite() {
  if (!globalThis.initSqlJs) {
    await new Promise((resolve,reject) => {
      const script = document.createElement("script")
      script.src = "/static/sql-wasm.js"
      script.onload = resolve
      script.onerror = reject
      document.head.appendChild(script)
    })
  }
  return globalThis.initSqlJs({locateFile: file => "/static/" + file, useOldExtensionFunctions:false})
}

function decode(text) {
  if (Uint8Array.fromBase64) return Uint8Array.fromBase64(text)
  const s = atob(text), bytes = new Uint8Array(s.length)
  for (let i = 0; i < s.length; i++) bytes[i] = s.charCodeAt(i)
  return bytes
}

function encode(bytes) {
  if (bytes.toBase64) return bytes.toBase64()
  const parts = []
  for (let i = 0; i < bytes.length; i += 24576)
    parts.push(btoa(String.fromCharCode.apply(null,bytes.subarray(i,i+24576))))
  return parts.join("")
}

export const database = {sqlite,encode,decode}
