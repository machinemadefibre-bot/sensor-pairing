import assert from "node:assert/strict"
import {receiverReview,recordReplacement,installedAt} from "../uni-x/src/domain/receiver.js"

const draft = room => ({
  project:"项目",room,receiver:"0007",cabinet:"0007",stage:"verify",pass:0,
  layout:[{cabinet:"C1",position:"触头",part:"螺帽",phase:"A"}],
  points:[null,{id:"X",raw:"X"}],photos:["tray"]
})
const first = draft("甲"), second = draft("乙")
const state = {records:[],paused:[first],draft:second}
const review = () => receiverReview(second,state,null,id=>({id,actual:1,status:0}))
assert.equal(review().complete,true)
first.stage="locked"
first.points[1].slot="A1"
assert.equal(review().flat[0].status,4)
assert.equal(review().complete,false)
second.stage="install"
second.points[1].slot="A1"
assert.equal(review().repairing,true)
assert.deepEqual(review().slots,[1])
first.stage="second"
first.points[1].skipped=true
assert.equal(review().complete,false)
second.points[1].id=second.points[1].raw="Y"
assert.equal(review().complete,true)
assert.equal(review().repairing,false)

const point = {slot:"A1",id:"X",installed:true,installPhoto:"old"}
const record = {points:[{},point],events:[],installed:1}
const previous = {...point}
recordReplacement(record,previous,point,"t1")
assert.deepEqual(point,previous)
assert.equal(record.events.length,0)
point.id="Y"
recordReplacement(record,previous,point,"t2")
assert.equal(installedAt(record,1),false)
assert.equal(point.installPhoto,undefined)
assert.equal(record.events[0].previousInstallation.installPhoto,"old")
console.log("PASS receiver reservations, correction and installation ownership")
