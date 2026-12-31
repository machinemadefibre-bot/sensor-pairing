let core,encoder,decoder,scratch,randomSource
export let pairing

// Bind the UI realm once. Workers own independent instances. The WeChat
// adapter passes the WXWebAssembly instance exports and its UTF-8 codecs.
// encodeInto returns {written}. decode must preserve an initial U+FEFF.
export function pairingCore(){return core}
export function pairingCodecs(){return {encoder,decoder}}
export function fillRandom(view){
  const result=randomSource(new Uint8Array(view.buffer,view.byteOffset,view.byteLength))
  if(result?.then)throw TypeError("随机源必须同步填充")
  return view
}
export function bindPairing(instance,codecs,randomFill=bytes=>crypto.getRandomValues(bytes)){
  randomSource=randomFill
  core=instance
  encoder=codecs?.encoder??new TextEncoder()
  decoder=codecs?.decoder??new TextDecoder("utf-8",{ignoreBOM:true})
  scratch=undefined
  first=slots(0)
  second=slots(1)
  pairing={
    reservePayload:instance.pairing_reserve_payload_bor_byte,
    markerVersion:instance.pairing_get_markerVersion,
    extensionOffset:instance.pairing_get_extensionOffset_byte,
    matchCabinet:instance.pairing_matches_cabinet,
    currentCabinet:instance.pairing_evaluate_currentCabinet,
    resolveCabinet:instance.pairing_resolve_cabinet,
    doorConflict:instance.pairing_has_doorConflict,
    switchCabinet:instance.pairing_switch_cabinet,
    validBoard:instance.pairing_is_validBoard,
    validCorner:instance.pairing_is_validCorner,
    validRegion:instance.pairing_is_validRegion,
    validPlan:instance.pairing_is_validPlan,
    validPoint:instance.pairing_is_validPoint,
    validRule:instance.pairing_is_validRule,
    deviceType:instance.pairing_get_deviceType,
    physicalSlot:instance.pairing_get_physicalSlot_elem,
    scanTarget:instance.pairing_get_scanTarget_elem,
    reviewState:instance.pairing_get_reviewState_bit,
    choosePass:instance.pairing_select_pass_elem,
    validateDraft:instance.pairing_validate_draft,
    appendAddress:instance.pairing_append_address,
    validField:instance.pairing_is_validField,
    validTemperature:instance.pairing_is_validTemperature,
    editPoint:instance.pairing_edit_point,
    advanceDraft:instance.pairing_advance_draft,
    sameRequest:instance.pairing_is_sameRequest,
    retryRequest:instance.pairing_should_retryRequest,
    scanIssue:instance.pairing_get_scanIssue,
    scanStatus:instance.pairing_get_scanStatus,
    prior:instance.pairing_set_priorReference,
    conflict:instance.pairing_find_conflict_elem,
    readable:instance.pairing_is_readable,
    isDevice:instance.pairing_is_device,
    liveAction:instance.pairing_get_liveAction,
    inputAction:instance.pairing_get_inputAction,
    voltageSource:instance.pairing_get_voltageSource,
    configurePoint:instance.pairing_configure_point,
    assignPoint:instance.pairing_assign_point,
    retakeRequest:instance.pairing_should_retakeRequest,
    scanDestination:instance.pairing_get_scanDestination,
    trayLock:instance.pairing_get_trayLock
  }
}


// UTF-16 input needs at most three UTF-8 bytes per code unit. Refresh the
// borrowed view whenever a WASM allocation replaces the memory buffer.
function payload(text){
  const size=text.length*3
  if(!scratch||scratch.buffer!==core.memory.buffer||scratch.length<size){
    const start=pairing.reservePayload(size)
    if(!start&&size)throw Error("图像缓冲不可用")
    scratch=new Uint8Array(core.memory.buffer,start,size)
  }
  return encoder.encodeInto(text,scratch).written
}
export function markerVersion(text){
  return typeof text==="string"&&text.startsWith("V")?pairing.markerVersion(payload(text)):0
}
export function trayFields(text){
  if(typeof text!=="string")return null
  const length=payload(text),end=pairing.extensionOffset(length)
  if(!end)return null
  const type=decoder.decode(scratch.subarray(scratch.indexOf(58)+1,end))
  return {type,extension:decoder.decode(scratch.subarray(end,length))}
}

export function traySlots(pass){
  return pass?second:first
}
let first,second
function slots(pass){
  return Array.from({length:13},(_,j)=>core.binding_get_logicalSlot_elem(pass,j)).filter(i=>i>=0)
}

export function receiverMold(face){
  const back=face==="back",cols=back?8:4,rows=back?3:4
  const key=back?"BACK24":"FRONT16"
  const corners=["TL","TR","BR","BL"].map((name,k)=>({
    x:k===1||k===2?439:21,y:k>1?491:21,tag:(back?"MB":"MF")+name
  }))
  const roi=[null]
  for(let r=0;r<rows;r++)for(let c=0;c<cols;c++){
    roi.push(back?{x:30.5+57*c,y:106+150*r,width:32,height:124}:
      {x:59+114*c,y:85+114*r,width:94,height:94})
  }
  return {key,face,cols,rows,roi,corners}
}
