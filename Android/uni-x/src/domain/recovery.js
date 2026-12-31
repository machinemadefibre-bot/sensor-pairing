import {pairing,traySlots,fillRandom} from "./pairing.js"
const corners=["左上 TL","右上 TR","右下 BR","左下 BL"]

export function scanFailure(result) {
  if(result.error)return result.error
  const issue=pairing.scanIssue(result.rc,result.mask,result.corners?.length??-1,result.issue??-1,!!result.raw,!!result.multiple)
  if(issue===1){
    const missing=corners.filter((_,i)=>!(result.mask&(1<<i)))
    const hint=result.sharp<12?" · 清晰度低":""
    return (missing.length===4?"定位失败 · 未读到角标":"定位失败 · 未读到 "+missing.join("、"))+hint
  }
  if(issue===2)return "定位失败 · "+corners[result.issue]+" 重复或位置冲突"
  return ["","","","定位失败 · 托盘信息不一致","定位失败 · 角标位置或方向错误",
    "定位失败 · 模具编号或角标不符","资源 · 图像缓冲不可用","识别 · 画面中有多个码","识别 · 未读到设备码"][issue]
}

// Only the destination(s) that a retry could overwrite matter. Edits in
// other slots do not invalidate a pending close-up.
function targetState(d,key,revision) {
  if(d.layout)return JSON.stringify([revision,d.base,d.receiver,!!d.backFirst,d.layout,d.points])
  const ids=key==="all"?traySlots(d.pass):
    typeof key==="number"?[key]:[]
  return JSON.stringify([revision,d.base,key==="all"?d.cabinet_type:"",...ids.map(i=>[d.config[i],d.points[i]])])
}
const token=()=>fillRandom(new Uint32Array(4)).join("-")
export function shotContext(d,key,revision){
  return {
    project:d.project,room:d.room,cabinet:d.cabinet,doorTag:d.doorTag??"",doorVersion:d.doorVersion,mode:d.mode,pass:d.pass,key,
    target:targetState(d,key,revision),source:d.photos.join("/"),
    tag:token()
  }
}
// A physical slot may be used twice. Bind a camera return to the locked
// cabinet revision, logical slot and device that launched it.
export function installationContext(r,index,screen){
  const {cabinet_id,revision,project,room,cabinet}=r
  const {slot,id}=r.points[index]
  return {key:"installation",tag:"install-"+token(),cabinet_id,revision,project,room,cabinet,
    slot,device:id,screen}
}
export function installationTarget(records,a){
  if(a?.key!=="installation")return null
  const record=records.find(r=>r.cabinet_id===a.cabinet_id&&(r.revision??0)===(a.revision??0)&&
    r.project===a.project&&r.room===a.room&&r.cabinet===a.cabinet)
  if(!record)return null
  const index=record.points.findIndex((p,i)=>i>0&&p?.slot===a.slot&&p.id===a.device)
  return index>0?{record,index}:null
}
// Physical layout normalization preserves the logical destination and edits.
export function rebaseShots(state,revisions){
  for(const a of [state.request,...(state.failed||[])]){
    if(!a?.target)continue
    const target=JSON.parse(a.target)
    if(!revisions.has(target[0]))continue
    target[0]=revisions.get(target[0])
    a.target=JSON.stringify(target)
  }
}
export function sameShot(a,d,revision){
  if(!a)return false
  const same=a.project===d.project&&a.room===d.room&&a.cabinet===d.cabinet&&a.mode===d.mode&&a.pass===d.pass&&
    a.source===d.photos.join("/")&&(a.doorTag??"")===(d.doorTag??"")&&a.doorVersion===d.doorVersion
  const kind=a.key==="all"?1:a.key==="asset"?2:typeof a.key==="number"?3:0
  return !!pairing.sameRequest(kind,same,!!a.target,same&&!!a.target&&a.target===targetState(d,a.key,revision),
    d.photos.length,d.points.length)
}
export function referenced(state,file){
  return state.request?.preview===file||[state.draft,...state.paused,...state.records].some(r=>r.finish===file||r.photos.includes(file)||
    r.points?.some(p=>p?.installPhoto===file)||r.events?.some(e=>e.previousInstallation?.installPhoto===file)) ||
    state.failed?.some(a=>a.file===file)
}
