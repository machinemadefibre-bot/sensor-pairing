import {pairing,markerVersion,cabinetFields} from "./pairing.js"
import {normalizeCatalog} from "../contracts/catalog.js"
/* Runtime projection of the three configuration tables. Input and output are
   plain data except for the compiled matchers, which never go into storage. */
const keys={t_mold_spec:"mold_code",t_point_template:"template_id",t_qr_rule:"rule_id"}
export const kinds=["","S1","S2","S3","S4","GW"]
export const typeNames=["待核验","触头型(S1)","表带型(S2)","母排型(S3)","温湿度型(S4)","采集器(GW)"]
const markers=["TL","TR","BR","BL"]
export function doorIdentity(text){
  const doorVersion=markerVersion(text)
  return doorVersion>0?{doorVersion,doorTag:text.slice(6)}:null
}
export function isDoorMarker(text){return markerVersion(text)!==0}
function extendedCabinet(body,decode){
  const fields=cabinetFields(body)
  if(!fields?.cabinet.trim())return null
  const {cabinet,extension}=fields
  const id=decode(extension,{version:2,cabinet})
  return id?.cabinet===cabinet?id:null
}
export function cabinetFromCode(payload,decode,rows,current,single,version=1){
  const marker=single?markerVersion(payload):0
  if(marker<0)return {error:"角标格式错误"}
  if(marker){
    version=marker
    payload=payload.slice(6)
  }
  const id=version===2?extendedCabinet(payload,decode):decode(payload)
  if(!id?.cabinet)return {error:"柜门码无效"}
  const matches=r=>pairing.matchCabinet(r.cabinet===id.cabinet,!!id.project,r.project===id.project,!!id.room,r.room===id.room)
  const selection=pairing.currentCabinet(!!current.cabinet,single,current.photos.length,matches(current))
  if(selection)return selection>0?{form:current}:{error:"柜号不符 · "+id.cabinet}
  let found,ambiguous=false
  for(const row of rows)if(matches(row)){
    if(found&&(found.project!==row.project||found.room!==row.room))ambiguous=true
    found=row
  }
  switch(pairing.resolveCabinet(single,marker,!!found,ambiguous)){
    case -2:return {error:"柜号重复，请先选柜"}
    case -1:return {error:"请先录入 · "+id.cabinet}
    case 1:return {form:found}
    default:return {form:{project:current.project,room:current.room,...id}}
  }
}
const slot=i=>i?"ABC"[(i-1)%3]+Math.ceil(i/3):"GW"
const isText=value=>typeof value==="string" && value.trim()!=="" && !value.includes("\0")
const numeric=value=>typeof value==="number"?value:NaN
function requireValue(ok,where){
  if(!ok) throw new Error(where)
}

function loadMold(row){
  const {mold_code:key,width_mm:w,height_mm:h,rows,cols,slot_roi_json:areas,corner_tags_json:tags}=row
  requireValue(isText(key)&&pairing.validBoard(numeric(w),numeric(h),numeric(rows),numeric(cols)),key)
  const corners=markers.map(k=>tags[k])
  for(let i=0;i<4;i++){
    const a=corners[i], b=corners[(i+1)%4], c=corners[(i+2)%4]
    requireValue(pairing.validCorner(w,h,numeric(a.x),numeric(a.y),b.x,b.y,c.x,c.y,
      isText(a.tag)&&a.tag==="MOLD|"+key+"|"+markers[i]),key)
  }
  const roi=Array.from({length:13},(_,i)=>areas[slot(i)])
  for(const r of Object.values(areas)){
    const {x,y,width,height}=r
    requireValue(pairing.validRegion(w,h,numeric(x),numeric(y),numeric(width),numeric(height)),key)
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
  requireValue(isText(id)&&isText(name)&&pairing.validPlan(molds.has(row.mold_code),numeric(n),Object.keys(map).length),id)
  const settings=[{label:"采集器",type:5,phase:"",offset:0}]
  for(let i=1;i<=n;i++){
    const q=map[slot(i)],physical=pairing.physicalSlot(i)
    const kind=kinds.indexOf(q.device_type)
    requireValue(pairing.validPoint(!!mold.roi[physical],isText(q.phase),isText(q.point_name),kind,numeric(q.addr_offset)),id)
    settings.push({label:q.point_name,type:kind,phase:q.phase,offset:q.addr_offset})
  }
  return {id,name,mold,settings,n}
}
function loadRule(row){
  const {rule_id:id,regex_pattern:pattern,id_group:key,type_group:kind,type_map_json:map,priority}=row
  requireValue(isText(pattern)&&isText(row.vendor_name)&&
    pairing.validRule(map.parser==="native",numeric(priority),numeric(key),numeric(kind),kind!=null),id)
  const re=new RegExp(pattern)
  if(map.parser==="native"){
    const type=pairing.deviceType(1,0,0,0,0)
    return raw=>re.test(raw)?[raw,type]:null
  }
  const codes=new Map(Object.entries(map.codes||{}))
  const prefixes=Object.entries(map.prefixes||{}).sort(([a],[b])=>b.length-a.length)
  for(const value of [...codes.values(),...prefixes.map(([,type])=>type)])
    requireValue(kinds.indexOf(value)>0,id)
  return raw=>{
    const match=re.exec(raw)
    if(!match)return null
    const device=match[key]
    const supplied=kind==null?null:match[kind]
    const prefix=!supplied&&device?prefixes.find(([prefix])=>device.startsWith(prefix))?.[1]:""
    const type=pairing.deviceType(0,!!device,!!supplied,kinds.indexOf(codes.get(supplied)??supplied),kinds.indexOf(prefix??""))
    return type===6?[raw,type]:[device,type]
  }
}
export function compileCatalog(data,tray=data.t_mold_spec[0]){
  const mold=loadMold(tray)
  const molds=new Set(data.t_mold_spec.map(row=>row===tray?mold.key:loadMold(row).key))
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
