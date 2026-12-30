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
    reservePayload:instance.external_pairing_callerThread_borrowed_unsignedChar_functionPtr_result_reservePayload_byte,
    markerVersion:instance.external_pairing_callerThread_x_int_function_result_markerVersion_x,
    extensionOffset:instance.external_pairing_callerThread_x_uint32T_function_result_extensionOffset_byte,
    matchCabinet:instance.external_pairing_callerThread_x_int_function_result_matchCabinet_x,
    currentCabinet:instance.external_pairing_callerThread_x_int_function_result_currentCabinet_x,
    resolveCabinet:instance.external_pairing_callerThread_x_int_function_result_resolveCabinet_x,
    doorConflict:instance.external_pairing_callerThread_x_int_function_result_doorConflict_x,
    switchCabinet:instance.external_pairing_callerThread_x_int_function_result_switchCabinet_x,
    validBoard:instance.external_pairing_callerThread_x_int_function_result_validBoard_x,
    validCorner:instance.external_pairing_callerThread_x_int_function_result_validCorner_x,
    validRegion:instance.external_pairing_callerThread_x_int_function_result_validRegion_x,
    validPlan:instance.external_pairing_callerThread_x_int_function_result_validPlan_x,
    validPoint:instance.external_pairing_callerThread_x_int_function_result_validPoint_x,
    validRule:instance.external_pairing_callerThread_x_int_function_result_validRule_x,
    deviceType:instance.external_pairing_callerThread_x_int_function_result_deviceType_x,
    physicalSlot:instance.external_pairing_callerThread_x_int_function_result_physicalSlot_x,
    scanTarget:instance.external_pairing_callerThread_x_int_function_result_scanTarget_x,
    reviewState:instance.external_pairing_callerThread_x_int_function_result_reviewState_x,
    choosePass:instance.external_pairing_callerThread_x_int_function_result_choosePass_x,
    validateDraft:instance.external_pairing_callerThread_x_int_function_result_validateDraft_x,
    appendAddress:instance.external_pairing_callerThread_x_int_function_result_appendAddress_x,
    validField:instance.external_pairing_callerThread_x_int_function_result_validField_x,
    validTemperature:instance.external_pairing_callerThread_x_int_function_result_validTemperature_x,
    editPoint:instance.external_pairing_callerThread_x_int_function_result_editPoint_x,
    advanceDraft:instance.external_pairing_callerThread_x_int_function_result_advanceDraft_x,
    sameRequest:instance.external_pairing_callerThread_x_int_function_result_sameRequest_x,
    retryRequest:instance.external_pairing_callerThread_x_int_function_result_retryRequest_x,
    scanIssue:instance.external_pairing_callerThread_x_int_function_result_scanIssue_x,
    scanStatus:instance.external_pairing_callerThread_x_int_function_result_scanStatus_x,
    prior:instance.external_pairing_callerThread_x_void_function_result_prior_x,
    conflict:instance.external_pairing_callerThread_x_int_function_result_conflict_x,
    readable:instance.external_pairing_callerThread_x_int_function_result_readable_x,
    isDevice:instance.external_pairing_callerThread_x_int_function_result_isDevice_x,
    liveAction:instance.external_pairing_callerThread_x_int_function_result_liveAction_x,
    inputAction:instance.external_pairing_callerThread_x_int_function_result_inputAction_x,
    voltageSource:instance.external_pairing_callerThread_x_int_function_result_voltageSource_x,
    configurePoint:instance.external_pairing_callerThread_x_int_function_result_configurePoint_x,
    assignPoint:instance.external_pairing_callerThread_x_void_function_result_assignPoint_x,
    retakeRequest:instance.external_pairing_callerThread_x_int_function_result_retakeRequest_x,
    scanDestination:instance.external_pairing_callerThread_x_int_function_result_scanDestination_x,
    trayLock:instance.external_pairing_callerThread_x_int_function_result_trayLock_x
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
  return Array.from({length:13},(_,j)=>core.logical_slot(pass,j)).filter(i=>i>=0)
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
