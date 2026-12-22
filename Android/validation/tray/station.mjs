import {bindPairing} from '../../uni-x/src/domain/pairing.js'
import fs from 'node:fs'
import assert from 'node:assert/strict'
import {stripTypeScriptTypes} from 'node:module'
import {pathToFileURL} from 'node:url'
const root='uni-x/src/',read=p=>fs.readFileSync(root+p,'utf8'),url=pathToFileURL(root).href
const {createReader}=await import(url+'domain/scan.js'),{compileCatalog,cabinetFromCode}=await import(url+'domain/catalog.js'),{readCabinet}=await import(url+'contracts/catalog.js')
let src=stripTypeScriptTypes(read("pages/pair/station.uts")).replace(/import .* from '(vue|.*web.js)'/g,'').replaceAll("'../../","'"+url).replace('return {s,start,','return {destination,receive,get db(){return db},s,start,')
globalThis.uni={pageScrollTo(){}}
let {createStation}=await import('data:text/javascript;base64,'+Buffer.from('const reactive=x=>x,connect=()=>globalThis.B;'+src).toString('base64'))
let reader=createReader(await WebAssembly.compile(fs.readFileSync('assets/pair-simd.wasm'))),projects=JSON.parse(read('domain/projects.json')),catalog=JSON.parse(read('domain/defaults.json'))
bindPairing(reader.C)
let m=compileCatalog(catalog).plans[3].mold,judge,targets,scan
globalThis.B={...reader,readCabinet,compileCatalog,projects,watchNotice(){},watchTheme(){},inbox:{entries:new Map(),accepted(){}},host:{ready(){},choose(){},discard(){}},openDatabase:state=>({state,save:()=>true,catalog:()=>catalog,revision:()=>1}),capture:(tag,m,t,j)=>{judge=j;targets=t},scan:()=>scan}
let a=createStation();await a.start();a.shoot("all",false)
let g=fs.readFileSync('out/AH01-long.rgba').filter((_,i)=>!(i%4))
let full=await reader.scanLive(g,3000,4000,m,targets)
let v1=await reader.scanLive(fs.readFileSync('out/AH01.rgba').filter((_,i)=>!(i%4)),3000,4000,m,targets)
let q=Buffer.alloc(1100*1100);for(let i=0;i<1100;i++)g.copy(q,1100*i,i*3000,i*3000+1100)
let single=await reader.scanLive(q,1100,1100,m,null)
console.log(full.mask,full.cabinetVersion,full.cabinetId.length,full.cabinetId.slice(0,50),v1.cabinetVersion,v1.cabinetId,single.raw.slice(0,30),single.multiple,full.batch.map(x=>x.raw))
assert.equal(single.raw,'V2:TL:'+full.cabinetId)
assert.equal(full.cabinetVersion,2);assert.equal(v1.cabinetVersion,1)
let changed={...full,cabinetId:full.cabinetId+":"},wrong={...full,cabinetId:full.cabinetId.replace("AH01","AH02")}
console.log([full,changed,wrong,v1,full,full].map(x=>judge(x).action))
let seen
B.readCabinet=(p,m)=>{seen=[p,m];return readCabinet(p,m)}
assert.equal(a.destination('asset',single).form.cabinet,'AH01')
assert.deepEqual(seen,[full.cabinetId.slice(6),{version:2,cabinet:'AH01'}])
let c="柜:🌍", ext="\ufeff甲\u001d::尾 ",body=Buffer.byteLength(c)+":"+c+ext
a.db.queue.push({...projects[0],cabinet:c})
for(const tag of ['TL','TR','BR','BL']){
assert.equal(a.destination("asset",{raw:"V2:"+tag+":"+body}).form.cabinet,c)
assert.deepEqual(seen,[ext,{version:2,cabinet:c}])
}
for(let broken of ['4:AH01','2:柜X','0:A','04:AH01X','4:AH0柜'])assert.ok(a.destination('asset',{raw:'V2:TL:'+broken}).error)
scan={...full,batch:full.batch.map(x=>x.i===1?{...x,point:null,raw:""}:x)}
await a.receive("photo1",a.db.request.tag)
assert.equal(a.db.draft.doorVersion,2);assert.equal(a.db.draft.doorTag,full.cabinetId)
for(let r of [changed,wrong,v1,{...full,cabinetVersion:1}])assert.ok(a.destination("all",r).error)
assert.equal(a.destination("all",full).form.cabinet,"AH01")
let b=createStation();await b.start();b.shoot("asset",true);scan=single;await b.receive('single',b.db.request.tag)
assert.equal(b.db.draft.cabinet,'AH01')
let {frame}=await import(url+'storage/projection.js')
assert.equal(b.db.draft.doorVersion,2)
assert.equal(b.db.draft.doorTag,full.cabinetId)
let saved=JSON.stringify([...frame(b.db,null).work])
assert.ok(saved.includes(full.cabinetId)&&saved.includes('doorVersion'))
for(let r of [changed,wrong,v1,{...full,cabinetVersion:1}]) assert.ok(b.destination('all',r).error)
assert.ok(b.destination('asset',{raw:single.raw+":"}).error)
assert.ok(b.destination('all',full).form)
b.toggle('cabinet');b.choose('AH01')
assert.equal(b.db.draft.doorTag,undefined)
assert.ok(b.destination('all',changed).form)
b.shoot("asset",true);scan={raw:"V1:TR:AH01"};await b.receive('v1',b.db.request.tag)
assert.equal(b.db.draft.doorVersion,1);assert.equal(b.db.draft.doorTag,'AH01')
assert.ok(b.destination('all',full).error)
b.shoot("asset",true);scan={raw:"AH01"};await b.receive('plain',b.db.request.tag)
assert.equal(b.db.draft.doorTag,undefined)
assert.ok(b.destination('all',full).form)
b.db.draft.photos=['old'];b.db.draft.doorTag='AH01'
assert.equal(b.destination('all',v1).form.cabinet,'AH01')
console.log("PASS V2 lock, manual release, V1 lock, bare release, legacy")
