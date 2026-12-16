import {pairingSnapshot} from "../contracts/ports.js"
import {pointRows, workbookRows} from "../contracts/sheets.js"

const entities = {"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}
const escaped = c => entities[c] ?? ""
function safe(value) {
  const text = String(value ?? "")
  return /[&<>"'\x00-\x08\x0b\x0c\x0e-\x1f]/.test(text)
    ? text.replace(/[&<>"'\x00-\x08\x0b\x0c\x0e-\x1f]/g, escaped) : text
}
function quote(value) {
  const text = String(value ?? "")
  const start = /^[=+\-@\t\r]/.test(text) ? "\"'" : "\""
  return start + (text.includes('"') ? text.replace(/"/g,'""') : text) + '"'
}

export function exportFiles(store, records, format) {
  const data = pairingSnapshot(store, records.map(record => record.cabinet_id))
  if (!data) return false
  const room = data.t_project_room[0]
  const prefix = [room.project_name,room.room_name,data.t_cabinet.length === 1 ? data.t_cabinet[0].cabinet_no : ""]
    .filter(Boolean).join("-")
  const name = prefix.replace(/[\\/:*?"<>|]/g, "_") + "-测温点表"
  if (format === 2) {
    Host.save(name+".json", "application/json", JSON.stringify(data))
  } else if (format === 1) {
    const rows = pointRows(data)
    const csv = rows.map(r => r.map(quote).join(",")).join("\r\n")
    Host.save(name+".csv", "text/csv", "\uFEFF" + csv + "\r\n")
  } else {
    saveWorkbook(name, workbookRows(data))
  }
  return true
}

function saveWorkbook(name, sheets) {
  const ns="http://schemas.openxmlformats.org/";
  const office=ns+"officeDocument/2006/relationships",sheet=ns+"spreadsheetml/2006/main";
  const xml='<?xml version="1.0" encoding="UTF-8" standalone="yes"?>';
  const files={};
  const typ="application/vnd.openxmlformats-officedocument.spreadsheetml.";
  files["[Content_Types].xml"]=xml+'<Types xmlns="'+ns+'package/2006/content-types"><Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension="xml" ContentType="application/xml"/><Override PartName="/xl/workbook.xml" ContentType="'+typ+'sheet.main+xml"/><Override PartName="/xl/styles.xml" ContentType="'+typ+'styles+xml"/>'+sheets.map((_,j)=>'<Override PartName="/xl/worksheets/sheet'+(j+1)+'.xml" ContentType="'+typ+'worksheet+xml"/>').join("")+'</Types>';
  const relationships=items=>xml+'<Relationships xmlns="'+ns+'package/2006/relationships">'+items.map(([type,path],i)=>'<Relationship Id="rId'+(i+1)+'" Type="'+office+'/'+type+'" Target="'+path+'"/>').join("")+'</Relationships>';
  files["_rels/.rels"]=relationships([["officeDocument","xl/workbook.xml"]]);
  files["xl/_rels/workbook.xml.rels"]=relationships([...sheets.map((_,j)=>["worksheet","worksheets/sheet"+(j+1)+".xml"]),["styles","styles.xml"]]);
  files["xl/workbook.xml"]=xml+'<workbook xmlns="'+sheet+'" xmlns:r="'+office+'"><sheets>'+sheets.map(([name],j)=>'<sheet name="'+name+'" sheetId="'+(j+1)+'" r:id="rId'+(j+1)+'"/>').join("")+'</sheets></workbook>';
  files["xl/styles.xml"]=xml+'<styleSheet xmlns="'+sheet+'"><fonts count="2"><font><sz val="11"/><name val="Microsoft YaHei"/></font><font><b/><sz val="11"/><color rgb="FF082242"/><name val="Microsoft YaHei"/></font></fonts><fills count="3"><fill><patternFill patternType="none"/></fill><fill><patternFill patternType="gray125"/></fill><fill><patternFill patternType="solid"><fgColor rgb="FF50C8FF"/></patternFill></fill></fills><borders count="1"><border/></borders><cellStyleXfs count="1"><xf/></cellStyleXfs><cellXfs count="2"><xf xfId="0"/><xf xfId="0" fontId="1" fillId="2" applyFill="1" applyFont="1"/></cellXfs><cellStyles count="1"><cellStyle name="Normal" xfId="0" builtinId="0"/></cellStyles></styleSheet>';
  const letter=i=>String.fromCharCode(65+i);
  for(let j=0;j<sheets.length;j++){
    const data=sheets[j][1];
    const cols=data[0].map((v,i)=>{
      const wide=Math.max(...data.slice(0,200).map(r=>String(r[i]).replace(/[^\x00-\xff]/g,"XX").length));
      return '<col min="'+(i+1)+'" max="'+(i+1)+'" width="'+Math.min(60,Math.max(8,wide+5))+'" customWidth="1"/>';
    }).join("");
    const columns = data[0].map((_,i) => '<c r="' + letter(i))
    const rows = data.map((values,y) => {
      const row = String(y+1)
      const style = row + (y ? '" s="0" ' : '" s="1" ')
      let xmlRow = '<row r="'+row+'" ht="'+(y?21:29)+'" customHeight="1">'
      for (let i=0; i<values.length; i++) {
        const value = values[i]
        xmlRow += columns[i]+style+(typeof value === "number"
          ? '><v>'+value+'</v></c>'
          : 't="inlineStr"><is><t xml:space="preserve">'+safe(value)+'</t></is></c>')
      }
      return xmlRow + '</row>'
    }).join("")
    files["xl/worksheets/sheet"+(j+1)+".xml"]=xml+'<worksheet xmlns="'+sheet+'"><sheetViews><sheetView workbookViewId="0"><pane ySplit="1" topLeftCell="A2" activePane="bottomLeft" state="frozen"/></sheetView></sheetViews><cols>'+cols+'</cols><sheetData>'+rows+'</sheetData><autoFilter ref="A1:'+letter(data[0].length-1)+data.length+'"/></worksheet>';
  }
  Host.save(name+".xlsx",typ+"sheet",JSON.stringify(files));
}

