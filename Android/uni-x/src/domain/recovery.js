const corners=["左上 TL","右上 TR","右下 BR","左下 BL"]

export function scanFailure(result) {
  if(result.error)return result.error
  if(result.rc===1 || result.rc===-1){
    const missing=corners.filter((_,i)=>!(result.mask&(1<<i)))
    if(result.rc===1&&missing.length<=1&&result.corners?.length===4-missing.length)return ""
    const hint=result.sharp<12?" · 清晰度低":""
    return (missing.length===4?"定位失败 · 未读到角标":"定位失败 · 未读到 "+missing.join("、"))+hint
  }
  if(result.rc===-2){
    if(result.issue>=0)return "定位失败 · "+corners[result.issue]+" 重复或位置冲突"
    if(result.issue===-4)return "定位失败 · 柜门信息不一致"
    return result.issue===-3?"定位失败 · 角标位置或方向错误":"定位失败 · 模具编号或角标不符"
  }
  if(result.rc===-3)return "资源 · 图像缓冲不可用"
  if(result.raw&&!result.multiple)return ""
  return result.multiple?"识别 · 画面中有多个码":"识别 · 未读到设备码"
}

// Only the destination(s) that a retry could overwrite matter. Edits in
// other slots do not invalidate a pending close-up.
function targetState(d,key,revision) {
  const ids=key==="all"?Array.from({length:d.pass?6:13},(_,i)=>i+(d.pass?13:0)):
    typeof key==="number"?[key]:[]
  return JSON.stringify([revision,d.base,...ids.map(i=>[d.config[i],d.points[i]])])
}
const token=()=>crypto.getRandomValues(new Uint32Array(4)).join("-")
export function shotContext(d,key,revision){
  return {
    project:d.project,room:d.room,cabinet:d.cabinet,doorTag:d.doorTag??"",doorVersion:d.doorVersion,mode:d.mode,pass:d.pass,key,
    target:targetState(d,key,revision),source:d.photos.join("/"),
    tag:token()
  }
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
  if(!a||a.project!==d.project||a.room!==d.room||a.cabinet!==d.cabinet||
     a.mode!==d.mode||a.pass!==d.pass||a.source!==d.photos.join("/")||(a.doorTag??"")!==(d.doorTag??"")||
     a.doorVersion!==d.doorVersion)return false
  if(a.key!=="all"&&a.key!=="asset"&&typeof a.key!=="number")return false
  // Older photos have no destination snapshot. They may fill an empty tray,
  // but cannot replace a verified value or an existing photo.
  if(!a.target)return a.key==="all"&&!d.photos.length&&!d.points.length
  return a.target===targetState(d,a.key,revision)
}
export function referenced(state,file){
  return [state.draft,...state.paused,...state.records].some(r=>r.finish===file||r.photos.includes(file)||
    r.points?.some(p=>p?.installPhoto===file)) ||
    state.failed?.some(a=>a.file===file)
}
