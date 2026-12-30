import {bindPairing} from '../../uni-x/src/domain/pairing.js'
import fs from 'node:fs'
import assert from 'node:assert/strict'
import {stripTypeScriptTypes} from 'node:module'
import {pathToFileURL} from 'node:url'
const root='uni-x/src/',read=p=>fs.readFileSync(root+p,'utf8'),url=pathToFileURL(root).href
const {createReader}=await import(url+'domain/scan.js'),{compileCatalog}=await import(url+'domain/catalog.js'),{readCabinet}=await import(url+'contracts/catalog.js')
let src=stripTypeScriptTypes(read("pages/pair/station.uts")).replace(/import .* from '(vue|.*web.js)'/g,'').replaceAll("'../../","'"+url).replace('return {s,start,','return {destination,receive,get db(){return db},s,start,')
globalThis.uni={pageScrollTo(){}}
let {createStation}=await import('data:text/javascript;base64,'+Buffer.from('const reactive=x=>x,connect=()=>globalThis.B;'+src).toString('base64'))
let reader=createReader(await WebAssembly.compile(fs.readFileSync('assets/pair-simd.wasm'))),projects=JSON.parse(read('domain/projects.json')),catalog=JSON.parse(read('domain/defaults.json'))
bindPairing(reader.C)
let m=compileCatalog(catalog).plans[3].mold,judge,targets,scan
globalThis.B={...reader,readCabinet,compileCatalog,projects,watchNotice(){},watchTheme(){},inbox:{entries:new Map(),accepted(){}},host:{ready(){},choose(){},discard(){}},openDatabase:state=>({state,save:()=>true,catalog:()=>catalog,revision:()=>1}),capture:(tag,m,t,j)=>{judge=j;targets=t},scan:()=>scan}
const image=fs.readFileSync('out/tray/full.gray')
for(const {cabinet} of projects.slice(0,2)){
 const a=createStation()
 await a.start()
 a.shoot("all",false)
 assert(!a.db.request)
 for(const raw of ["V1:TL:AH01","V2:TL:4:AH01X","V3:TL:5:KYN28","MOLD|12P_V1|TL"])
   assert(a.destination("asset",{raw}).error)
 a.shoot("asset",true)
 scan={raw:cabinet}
 await a.receive('door',a.db.request.tag)
 assert.equal(a.db.draft.cabinet,cabinet)
 a.shoot("all",false)
 const full=await reader.scanLive(image.subarray(8),image.readUInt32LE(0),image.readUInt32LE(4),m,targets)
 assert.equal(full.cabinetVersion,3)
 assert.equal(a.destination("all",full).form.cabinet,cabinet)
 const wrong={...full,cabinetId:"3:GGD"}
 assert.match(a.destination("all",wrong).error,/柜型不符/)
 assert.equal(a.destination("all",{...full,cabinetId:"",cabinetVersion:0}).form.cabinet,cabinet)
 scan={...full,batch:full.batch.map(x=>x.i===1?{...x,point:null,raw:""}:x)}
 await a.receive("photo1",a.db.request.tag)
 assert.equal(a.db.draft.doorVersion,3)
 assert.equal(a.db.draft.doorTag,full.cabinetId)
 assert.equal(a.db.draft.cabinet,cabinet)
 assert(a.destination("all",{...full,cabinetId:full.cabinetId+":"}).error)
 assert.equal(a.destination("all",full).form.cabinet,cabinet)
}
console.log("PASS same tray across two distinct cabinets, marker isolation and rescan lock")
