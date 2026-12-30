import {Workbook, SpreadsheetFile, FileBlob} from "@oai/artifact-tool"
import fs from 'node:fs/promises'

const out=process.argv[2] || 'outputs/pointbook'
await fs.mkdir(out,{recursive:true})
const source=await fs.readFile(process.argv[3] || '交付/项目制码数据/双面托盘/槽位核对.csv','utf8')
const csv=await Workbook.fromCSV(source,{sheetName:'槽位核对'})
const records=csv.worksheets.getItemAt(0).getUsedRange().values.slice(1)
const dual=process.argv[4]==='--dual'
const rows=records.map(r=>[r[1],dual?'1203':String(r[2]),r[4],r[5],r[3],r[6],r[10]||null])
const header=['配电室','收发器编号','柜号','柜内位置','传感器种类','相别','规格']
const choices=[
 ['上触头','下触头','上动触头','上静触头','下动触头','下静触头','母排','电缆头','电缆头Ⅱ','电缆头Ⅲ','柜内环境'],
 ['螺帽','垫片','L型垫片','卡扣','套环','绝缘塞','柔性标签'],
 ['A','B','C','N','环境温度'],
 ['M8','M10','M12','M14','M16','M18','M20']
]
for(const sample of dual?[true]:[false,true]){
 const wb=Workbook.create({defaultFont:'Helvetica Neue'})
 const dict=wb.worksheets.add('基础信息'),main=wb.worksheets.add('测温点表')
 for(const sheet of [dict,main]){
   sheet.freezePanes.freezeRows(3)
   sheet.showGridLines=true
   const area=sheet.getRange('A1:G50')
   area.format.font={name:'Helvetica Neue',size:10,color:'#000000'}
   area.format.verticalAlignment='center'
   area.format.rowHeight=20
   area.format.columnWidth=18
   sheet.getRange('B1').format.columnWidth=28
   sheet.getRange('B4:C3003').setNumberFormat('@')
   sheet.getRange('A3:G3').values=[header]
   sheet.getRange('A3:G3').format.font.bold=true
 }
 dict.getRange('A1').values=[['项目名称']]
 if(sample)dict.getRange('B1').values=[[dual?'双面配对示例项目':records[0][0]]]
 main.getRange('A1').values=[['项目']]
 main.getRange('B1').formulas=[[`=IF('基础信息'!B1="","",'基础信息'!B1)`]]
 if(sample)main.getRange('A4:G'+(rows.length+3)).values=rows
 for(const [i,col] of [...'ABCDEFG'].entries()){
  const items=i<3 ? sample?[...new Set(rows.map(r=>r[i]))]:[] : choices[i-3]
  if(items.length)dict.getRangeByIndexes(3,i,items.length,1).values=items.map(x=>[x])
  const ref=`"'基础信息'!$${col}$4:$${col}$"&MAX(4,3+COUNTA(INDIRECT("'基础信息'!$${col}$4:$${col}$1048576")))`
  const condition={F:'$E4<>"柔性标签"',G:'OR($E4="螺帽",$E4="垫片",$E4="L型垫片")'}[col]
  const formula1=condition ? `INDIRECT(IF(${condition},${ref},"'基础信息'!$H$4"))` : `INDIRECT(${ref})`
  main.dataValidations.add({range:col+'4:'+col+'1048576',ignoreBlanks:Boolean(condition),rule:{type:'list',formula1}})
 }
 wb.recalculate()
 const file=out+'/'+(dual?'同收发器双面示例':sample?'配对点表示例':'通用配对点表')+'.xlsx'
 await (await SpreadsheetFile.exportXlsx(wb)).save(file)
 const check=await SpreadsheetFile.importXlsx(await FileBlob.load(file))
 console.log((await check.inspect({kind:'table',range:'测温点表!A1:G5',include:'values',maxChars:480})).ndjson)
 console.log((await check.inspect({kind:'match',searchTerm:'#REF!|#DIV/0!|#VALUE!|#NAME\\?|#N/A',options:{useRegex:true,maxResults:2}})).ndjson)
 for(const [sheetName,range] of [['测温点表','A1:G18'],['基础信息','A1:G15']]){
   const img=await check.render({sheetName,range,scale:1})
   await fs.writeFile(out+'/'+sample+sheetName+'.png',new Uint8Array(await img.arrayBuffer()))
 }
}
