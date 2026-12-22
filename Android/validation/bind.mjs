import {readFileSync} from "node:fs"
import {createReader} from "../uni-x/src/domain/scan.js"
import {bindPairing} from "../uni-x/src/domain/pairing.js"

const module=new WebAssembly.Module(readFileSync(new URL("../assets/pair.wasm",import.meta.url)))
bindPairing(createReader(module).C)
