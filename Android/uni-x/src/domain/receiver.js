import {pairing} from "./pairing.js"
import {typeNames} from "./catalog.js"
import {placeReceiver} from "./placement.js"

// A receiver can span arbitrarily many trays. Decode each sensor with the
// existing device parser, then compare identities across the entire order.
export function sensorReading(bridge,catalog,raw,manual,many){
  const core=bridge.C
  const [text,kind]=catalog.decode(raw)
  if(!bridge.put(text))return null
  pairing.assignPoint(1,manual,kind,many)
  const actual=core.pairing_get_actualType(1)
  pairing.configurePoint(1,false,0,actual>=1&&actual<=4?actual:1)
  return {actual,id:bridge.read(core.pairing_get_deviceIdentifier_bor_byte(1)),status:pairing.scanStatus(1),
    warn:core.pairing_get_warningTemperature_degC(1),alarm:core.pairing_get_alarmTemperature_degC(1)}
}

export function receiverReview(d,records,bridge,catalog,correcting){
  const trays=placeReceiver(d.layout,d.backFirst)
  const flat=[],seen=new Map()
  const incoming=new Set(d.points.filter(p=>p?.id).map(p=>p.id))
  if(incoming.size)for(const record of records)if(record!==correcting){
    for(const p of record.points)if(p.slot!=="GW"&&incoming.has(p.id))seen.set(p.id,{source:[record.project,record.room,p.cabinet||record.cabinet,p.slot].join(" · ")})
  }
  for(const tray of trays)for(const c of tray.cells)if(c.i){
    const p=d.points[c.i]
    const read=sensorReading(bridge,catalog,p?.raw||"",p?.manual||0,p?.amb||0)
    const phase=!c.phase?"":c.phase==="环境温度"?c.phase:c.phase+"相"
    const label=[c.part,c.spec].filter(Boolean).join(" ")
    Object.assign(c,read,{name:[c.cabinet,c.position,phase,label].filter(Boolean).join(" · "),label,phaseTag:"",
      type:typeNames[read.actual],offset:c.i-1,source:c.cabinet+" · "+c.slot})
    if(c.id&&c.actual!==5){
      const prior=seen.get(c.id)
      if(prior){
        c.status=4
        c.conflict=prior.source
        if(prior.i&&(prior.pass===c.pass||correcting)){prior.status=4;prior.conflict=c.source}
      }else seen.set(c.id,c)
    }
    flat[c.i-1]=c
  }
  const retakes=new Set()
  for(const c of flat){
    c.style=["ok","off","miss","bad","bad","miss","bad","bad"][c.status]
    c.result=c.status===0?c.id.slice(-4):["","未绑定","未识别","格式错","编号重复","核类型","型号不符","多码"][c.status]
    if(c.status&&d.photos[c.pass])retakes.add(c.pass)
  }
  const pending=trays.find(t=>!d.photos[t.pass])
  const visible=correcting?flat:flat.filter(c=>c.pass===d.pass)
  return {trays,flat,retakePasses:[...retakes],nextPass:!!pending&&!retakes.size&&!!d.photos[d.pass],
    complete:!pending&&!retakes.size,slots:visible.map(c=>c.i),slotNames:visible.map(c=>c.slot),
    good:visible.filter(c=>!c.status).length,enabled:visible.length,
    rows:visible.map(c=>({cells:[c],label:""})),axes:[],multiPass:trays.length>1,
    gw:{id:d.receiver,status:0,style:"ok"},pass:d.pass,ready:d.stage==="verify",photos:[...d.photos],draftTitle:d.receiver}
}
