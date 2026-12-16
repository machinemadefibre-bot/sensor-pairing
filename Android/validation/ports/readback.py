"""Read the exported Excel parts through a second implementation and compare against JSON/CSV."""
import csv, io, json, zipfile, sys
from pathlib import Path
import docx
import openpyxl
d=Path(__file__).resolve().parents[2]/"out"/"ports"
content=json.loads((d/"json.txt").read_text(encoding="utf-8"))
parts=json.loads((d/"workbook.txt").read_text(encoding="utf-8"))
cells=list(csv.reader(io.StringIO((d/"csv.txt").read_text(encoding="utf-8-sig"))))
buf=io.BytesIO()
with zipfile.ZipFile(buf,"w",compression=zipfile.ZIP_DEFLATED) as zf:
    for path,text in parts.items(): zf.writestr(path,text)
book=openpyxl.load_workbook(io.BytesIO(buf.getvalue()),read_only=True)
assert book.sheetnames==["整站汇总点表","柜体与采集器通信参数表","调试人员、时间与异常核验日志"]
points,cabinets,logs=[list(sh.values) for sh in book]
assert len(points)==len(cells)==1+len(content["t_pairing_point"])
assert len(cabinets)==1+len(content["t_cabinet"])
assert cells==[["" if v is None else str(v) for v in row] for row in points]
assert cells[0]==["序","柜号/柜名","槽位","监测点位","相别","传感器 ID","设备类型","绑定采集器","寄存器","预警/报警"]
if len(sys.argv)==2:
    word=docx.Document(sys.argv[1])
    tbl=next(t for t in word.tables if t.rows[0].cells[0].text=="序" and len(t.rows[0].cells)==10)
    assert [c.text for c in tbl.rows[0].cells]==cells[0]
    table=next(t for t in word.tables if t.rows[0].cells[0].text=="数据表名称")
    count=0
    for r in table.rows[1:]:
        name=r.cells[1].text.strip()
        declared=[field.strip() for field in r.cells[2].text.split("（")[0].split(",")]
        assert content[name] and all(set(declared)<=row.keys() for row in content[name])
        count+=len(declared)
    assert count==47
    print(f"{count} fields across six tables and 10 header cells checked from DOCX")
cab={r["cabinet_id"]:r for r in content["t_cabinet"]}
for i,p in enumerate(content["t_pairing_point"],start=1):
    c=cab[p["cabinet_id"]]
    assert cells[i][0:6]==[str(i),c["cabinet_no"]+" "+c["cabinet_name"],p["slot_code"],p["point_name"],p["phase"]+"相",p["device_id"]]
    assert cells[i][6]==dict(S1="触头型(S1)",S2="表带型(S2)",S3="母排型(S3)")[p["device_type"]]
    assert cells[i][7:]==[c["collector_id"],str(p["reg_addr"]),str(p["warn_temp"])+"/"+str(p["alarm_temp"])+"℃"]
for r,c in zip(cabinets[1:],content["t_cabinet"]):
    assert r[3:9]==(c["cabinet_no"],c["cabinet_name"],c["cabinet_type"],c["collector_id"],c["comm_addr"],c["base_addr"])
assert any(row[8]=='复核 "&" <电缆头>' for row in logs[1:])
assert all(row[2:4]==("城南站","配电室 1") for row in logs[1:])
print(f"Matched Excel, CSV, JSON: {len(points)-1} sensors, {len(cabinets)-1} cabinets, {len(logs)-1} log rows")
