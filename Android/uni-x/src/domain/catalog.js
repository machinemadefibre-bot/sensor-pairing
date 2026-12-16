import {normalizeCatalog} from "../contracts/catalog.js"
/* Runtime projection of the three configuration tables. Input and output are
   plain data except for the compiled matchers, which never go into storage. */
const keys={t_mold_spec:"mold_code",t_point_template:"template_id",t_qr_rule:"rule_id"}
export const kinds=["","S1","S2","S3","S4","GW"]
export const typeNames=["待核验","触头型(S1)","表带型(S2)","母排型(S3)","温湿度型(S4)","采集器(GW)"]
const markers=["TL","TR","BR","BL"]
const doorPrefix=/^V([12]):(?:TL|TR|BR|BL):/
export function doorIdentity(text){
  const prefix=doorPrefix.exec(text)
  return prefix?{doorVersion:Number(prefix[1]),doorTag:text.slice(prefix[0].length)}:null
}
export function isDoorMarker(text){
  return /^V\d+:/.test(text)
}
// V2 counts UTF-8 bytes. Only the length field has a delimiter. The
// cabinet number and the extension can both contain colons and GS.
function extendedCabinet(body,decode){
  const field=/^([1-9][0-9]*):/.exec(body)
  if(!field)return null
  const bytes=new TextEncoder().encode(body.slice(field[0].length))
  const end=Number(field[1])
  if(end>=bytes.length||(bytes[end]&192)===128)return null
  const utf8=new TextDecoder("utf-8",{ignoreBOM:true})
  const cabinet=utf8.decode(bytes.subarray(0,end))
  if(!cabinet.trim())return null
  const id=decode(utf8.decode(bytes.subarray(end)),{version:2,cabinet})
  return id?.cabinet===cabinet?id:null
}
export function cabinetFromCode(payload,decode,rows,current,single,version=1){
  const tagged=single&&isDoorMarker(payload)
  if(tagged){
    const marker=doorIdentity(payload)
    if(!marker)return {error:"角标格式错误"}
    version=marker.doorVersion
    payload=marker.doorTag
  }
  const id=version===2?extendedCabinet(payload,decode):decode(payload)
  if(!id?.cabinet)return {error:"柜门码无效"}
  const matches=r=>r.cabinet===id.cabinet&&(!id.project||r.project===id.project)&&(!id.room||r.room===id.room)
  if(current.cabinet&&(!single||current.photos.length||matches(current))){
    return matches(current)?{form:current}:{error:"柜号不符 · "+id.cabinet}
  }
  const choices=new Map()
  for(const r of rows)if(matches(r))choices.set(JSON.stringify([r.project,r.room]),r)
  if(choices.size>1)return {error:"柜号重复，请先选柜"}
  if(choices.size)return {form:choices.values().next().value}
  // A standalone legacy door scan can still add a number in the current room.
  if(single&&!tagged)return {form:{project:current.project,room:current.room,...id}}
  return {error:"请先录入 · "+id.cabinet}
}
const slot=i=>i?"ABC"[(i-1)%3]+Math.ceil(i/3):"GW"
const isText=value=>typeof value==="string" && value.trim()!=="" && !value.includes("\0")
const uint=value=>Number.isSafeInteger(value) && value>=0
function requireValue(ok,where){
  if(!ok) throw new Error(where)
}

function loadMold(row){
  const {mold_code:key,width_mm:w,height_mm:h,rows,cols,slot_roi_json:areas,corner_tags_json:tags}=row
  const onBoard=(x,y)=>Number.isFinite(x)&&Number.isFinite(y)&&x>=0&&y>=0&&x<=w&&y<=h
  requireValue(isText(key)&&Number.isFinite(w)&&Number.isFinite(h)&&w>0&&h>0&&uint(rows)&&rows>0&&uint(cols)&&cols>0,key)
  const corners=markers.map(k=>tags[k])
  for(let i=0;i<4;i++){
    const a=corners[i], b=corners[(i+1)%4], c=corners[(i+2)%4]
    requireValue(onBoard(a.x,a.y)&&isText(a.tag)&&a.tag==="MOLD|"+key+"|"+markers[i],key)
    requireValue((b.x-a.x)*(c.y-b.y)>(b.y-a.y)*(c.x-b.x),key)
  }
  const roi=Array.from({length:13},(_,i)=>areas[slot(i)])
  for(const r of Object.values(areas)){
    const {x,y,width,height}=r
    requireValue(Number.isFinite(width)&&Number.isFinite(height)&&width>0&&height>0&&onBoard(x,y)&&
      onBoard(x-width/2,y-height/2)&&onBoard(x+width/2,y+height/2),key)
  }
  requireValue(roi[0],key)
  return {key,roi,corners,rows,cols}
}
// A point template controls labels, types and addresses. The printed tray
// determines all corner identities and sampling areas, including pass two.
export function standardLayout(data,tray){
  return {
    t_mold_spec:[tray],
    t_point_template:data.t_point_template.map(row=>({...row,mold_code:tray.mold_code})),
    t_qr_rule:data.t_qr_rule
  }
}
function loadPlan(row,molds,mold){
  const {template_id:id,template_name:name,point_count:n,slot_mapping_json:map}=row
  requireValue(isText(id)&&isText(name)&&molds.has(row.mold_code)&&uint(n)&&n>0&&n<=18&&Object.keys(map).length===n,id)
  const settings=[{label:"采集器",type:5,phase:"",offset:0}]
  for(let i=1;i<=n;i++){
    const q=map[slot(i)],physical=1+(i-1)%12
    const kind=kinds.indexOf(q.device_type)
    requireValue(mold.roi[physical]&&isText(q.phase)&&isText(q.point_name)&&
      kind>0&&kind<5&&Number.isSafeInteger(q.addr_offset),id)
    settings.push({label:q.point_name,type:kind,phase:q.phase,offset:q.addr_offset})
  }
  return {id,name,mold,settings,n}
}
function loadRule(row){
  const {rule_id:id,regex_pattern:pattern,id_group:key,type_group:kind,type_map_json:map,priority}=row
  requireValue(isText(pattern)&&isText(row.vendor_name)&&Number.isSafeInteger(priority)&&
    (kind==null||uint(kind))&&(map.parser==="native"||uint(key)),id)
  const re=new RegExp(pattern)
  if(map.parser==="native") return raw=>re.test(raw)?[raw,-1]:null
  const codes=new Map(Object.entries(map.codes||{}))
  const prefixes=Object.entries(map.prefixes||{}).sort(([a],[b])=>b.length-a.length)
  for(const value of [...codes.values(),...prefixes.map(([,type])=>type)])
    requireValue(kinds.indexOf(value)>0,id)
  return raw=>{
    const match=re.exec(raw)
    if(!match)return null
    const device=match[key]
    if(!device)return [raw,6]
    const supplied=kind==null?null:match[kind]
    const type=supplied ? codes.get(supplied)??supplied : prefixes.find(([prefix])=>device.startsWith(prefix))?.[1]??""
    const index=kinds.indexOf(type)
    return index<0?[raw,6]:[device,index]
  }
}
export function compileCatalog(data,tray=data.t_mold_spec[0]){
  const mold=loadMold(tray)
  const molds=new Set(data.t_mold_spec.map(row=>loadMold(row).key))
  const plans=data.t_point_template.map(row=>loadPlan(row,molds,mold))
  const rules=data.t_qr_rule.slice().sort((a,b)=>b.priority-a.priority).map(loadRule)
  return {plans,decode(raw){
    if(!raw)return ["",-1]
    for(const rule of rules) {
      const result=rule(raw)
      if(result)return result
    }
    return [raw,6]
  }}
}
export function previewCatalog(current,patch){
  patch=normalizeCatalog(patch)
  requireValue(patch,"配置包")
  const merged={}
  for(const [k,key] of Object.entries(keys)){
    const rows=new Map([...current[k],...patch[k]].map(r=>[r[key],r]))
    merged[k]=Array.from(rows.values())
  }
  const tray=current.t_mold_spec[0]
  return {...compileCatalog(merged,tray),data:standardLayout(merged,tray)}
}
