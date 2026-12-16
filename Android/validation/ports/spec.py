"""Build the independent V1.0 data contracts and validate them using local schemas."""
import json, os
from pathlib import Path
from copy import deepcopy
from jsonschema import Draft202012Validator as Validator
from openapi_spec_validator import validate

android = Path(__file__).resolve().parents[2]
src = android / "uni-x" / "src"
out = android / "out" / "ports"
package = Path(os.environ.get("PAIR_CONTRACTS",android.parent / "交付" / "接口与数据规范"))
package.mkdir(exist_ok=True)
def load(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))
def emit(name, data):
    (package/name).write_text(json.dumps(data,ensure_ascii=False,indent=2)+"\n",encoding="utf-8")
def obj(fields,required=None,**kwargs):
    return dict(type="object", properties=fields,
                required=list(fields) if required is None else required, **kwargs)
def array(items):
    return dict(type="array",items=items)
def mapping(values,**kwargs):
    return dict(type="object",additionalProperties=values,**kwargs)
def ref(key):
    return {"$ref":"#/components/schemas/"+key}
num={"type":"number"}
integer={"type":"integer"}
string={"type":"string"}
nullable={"type":["string","null"]}
opt_num={"type":["number","null"]}
opt_int={"type":["integer","null"]}
version={"type":"string","const":"1.0"}
key={"type":"string","pattern":r"\S"}
roi=obj(dict(x=num,y=num,width=num,height=num))
corner=obj(dict(x=num,y=num,tag=key))
slot=obj(dict(phase=key,point_name=key,device_type=key,addr_offset=integer))
type_map=obj(dict(parser=string,codes=mapping(key),prefixes=mapping(key)),required=[])
tables={
 "t_project_room":dict(project_id=key,project_name=string,room_name=string,voltage_level=nullable,
     sync_status=string,room_id=key),
 "t_cabinet":dict(cabinet_id=key,room_id=key,cabinet_no=key,cabinet_name=nullable,
     cabinet_type=nullable,template_id=nullable,collector_id=nullable,comm_addr=nullable,status=string,
     catalog_revision=integer,revision=integer,installed=opt_int,finish_photo_url=nullable,
     collector_raw_code=nullable,operator=nullable,paired_at=nullable,base_addr=opt_int),
 "t_mold_spec":dict(mold_code=key,rows=integer,cols=integer,width_mm=num,height_mm=num,
     slot_roi_json=mapping(roi,required=["GW"]),corner_tags_json=obj(dict.fromkeys(["TL","TR","BR","BL"],corner))),
 "t_point_template":dict(template_id=key,template_name=key,point_count=integer,mold_code=key,
     slot_mapping_json=mapping(slot)),
 "t_qr_rule":dict(rule_id=key,vendor_name=key,regex_pattern=key,id_group=opt_int,type_group=opt_int,
     type_map_json=type_map,priority=integer),
 "t_pairing_point":dict(record_id=key,cabinet_id=key,slot_code=key,point_name=nullable,phase=nullable,
     device_id=nullable,device_type=nullable,reg_addr=opt_int,warn_temp=opt_num,alarm_temp=opt_num,
     verify_mode=nullable,raw_photo_url=nullable,operator=nullable,paired_at=nullable,
     note=nullable,physical_slot=nullable,pass_index=opt_int,raw_code=nullable,slot_order=integer),
 "t_operation_log":dict(log_id=key,cabinet_id=key,operator=nullable,action=string,operated_at=string),
}
config=["t_mold_spec","t_point_template","t_qr_rule"]
patch=obj({"schema_version":version,**{t:array(obj(tables[t])) for t in config}},["schema_version"],
         additionalProperties=False,
         anyOf=[{"required":[t],"properties":{t:{"minItems":1}}} for t in config])
for t in config:
    tables[t]={**tables[t],"catalog_revision":integer}
snapshot=obj({"schema_version":version,**{t:array(obj(cols)) for t,cols in tables.items()}})
for t in ("t_cabinet","t_pairing_point"):
    tables[t]["install_photo_status"]={"type":"string","enum":["unrecorded","captured","unavailable"]}
tables["t_pairing_point"]["install_photo_url"]=nullable
for filename,schema,title in [("pairing",snapshot,"传感器配对点表"),("catalog",patch,"传感器配对配置增量")]:
    standalone={"$schema":"https://json-schema.org/draft/2020-12/schema","title":title,**schema}
    Validator.check_schema(standalone)
    emit(filename+".schema.json",standalone)
defaults=load(src/"domain"/"defaults.json")
demo=load(package/"catalog-patch.example.json")
Validator(patch).validate(defaults)
Validator(patch).validate(demo)
emit("catalog-default.example.json",defaults)
rows=load(out/"json.txt")
Validator(snapshot).validate(rows)
assert not Validator(patch).is_valid(rows)
assert not Validator(snapshot).is_valid(demo)
# Restrict the generated fixture to one actual synthetic cabinet while keeping its FK graph.
sample=deepcopy(rows)
cid=sample["t_cabinet"][0]["cabinet_id"]
for k in ["t_cabinet","t_pairing_point","t_operation_log"]:
    sample[k]=[r for r in sample[k] if r["cabinet_id"]==cid]
Validator(snapshot).validate(sample)
emit("pairing.example.json",sample)

event=dict(event_id=key,cabinet_id=key,revision=integer)
op={ "openapi":"3.1.1",
     "info":{"title":"传感器配对离线版预留接口","version":"1.0.0",
             "description":"供未来服务实现与对接评审。路径、回执和错误结构由应用定义，尚未部署。"},
     "paths":{}, "components":{"schemas":{
        "Pairing":snapshot, "CatalogPatch":patch,
        "SyncRequest":obj({**event,"snapshot":ref("Pairing")}),
        "SyncAck":obj({**event,"accepted":{"type":"boolean"},"reason":string},[*event,"accepted"]),
        "Notification":obj(dict(event_id=key,snapshot=ref("Pairing"))),
        "Receipt":obj(dict(receipt_id=key,accepted={"type":"boolean"})),
        "Recognition":obj(dict(mold_code=key,slots=array(obj(dict(slot_code=key,status=string,
           raw_code=nullable,device_id=nullable,device_type=nullable))))),
        "Problem":obj(dict(code=key,message=string)),
        "CollectorProfile":obj(dict(profile=key,snapshot=ref("Pairing"))),
        "Artifact":obj(dict(filename=key,media_type=key,content_base64={"type":"string","contentEncoding":"base64"})),
     }}}
def body(name):
    return {"content":{"application/json":{"schema":ref(name)}}}
def operation(action,label,result,request=None):
    data={"operationId":action, "summary":label,
          "responses":{"200":{"description":"已返回业务结果，接受状态按回执字段判定",**body(result)},
                       "default":{"description":"处理未完成，保留未确认记录",**body("Problem")}}}
    if request:
        data["requestBody"]={"required":True,**body(request)}
    return data
paths=op["paths"]
paths["/v1/pairing-events"]={"post":operation("sync","按事件编号幂等同步单柜配对","SyncAck","SyncRequest")}
paths["/v1/projects/{project_id}"]={"get":{**operation("project","读取项目、历史绑定及配置","Pairing"),
  "parameters":[{"in":"path","name":"project_id","required":True,"schema":key}]}}
paths["/v1/rooms/publish"]={"post":operation("publish","向平台提交配电室点表","Receipt","Pairing")}
paths["/v1/collector-configs"]={"post":operation("configure","由厂商适配器转换单柜主机配置","Artifact","CollectorProfile")}
image=dict(template_id=key,mold_code=key,pass_index=integer,image={"type":"string","format":"binary"})
paths["/v1/recognitions"]={"post":{**operation("recognize","整盘原图识别并逐槽返回状态","Recognition"),
    "requestBody":{"required":True,"content":{"multipart/form-data":{"schema":obj(image)}}}}}
op["webhooks"]={"pairing":{"post":operation("webhook","将配对事件投递到订阅方","Receipt","Notification")}}
validate(op)
emit("openapi.json",op)
print("valid OpenAPI 3.1.1 |",len(paths),"paths + webhook | valid JSON Schema 2020-12 |",
      len(rows['t_cabinet']),"cabinets",len(rows['t_pairing_point']),"points")
