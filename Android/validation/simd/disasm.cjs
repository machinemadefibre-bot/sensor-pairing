const fs=require('node:fs'), inspector=require('node:inspector'),crypto=require('node:crypto')
const s=new inspector.Session()
s.connect()
let lines
function request(method,params={}){
  let res,error
  s.post(method,params,(err,v)=>{res=v;error=err})
  if(error)throw error
  return res
}
s.on('Debugger.scriptParsed',({params})=>{
  if(params.scriptLanguage!=='WebAssembly')return
  const {streamId,chunk,totalNumberOfLines}=request('Debugger.disassembleWasmModule',{scriptId:params.scriptId})
  lines=chunk.lines
  while(lines.length<totalNumberOfLines)lines.push(...request('Debugger.nextWasmDisassemblyChunk',{streamId}).chunk.lines)
})
request('Debugger.enable')
for(const path of process.argv.slice(2)){
  const b=fs.readFileSync(path)
  new WebAssembly.Module(b)
  const funcs={}
  let name
  for(const line of lines){
    const header=line.match(/^  \(func (\S+)/)
    if(header){
      name=header[1]
      funcs[name]={operations:{},calls:new Set()}
    }
    const op=line.trim().match(/^((?:v128|i\d+x\d+|f\d+x\d+)\.\S+)/)
    if(op)funcs[name].operations[op[1]]=(funcs[name].operations[op[1]]||0)+1
    const call=line.trim().match(/^call (\S+)/)
    if(call)funcs[name].calls.add(call[1])
  }
  const vector=Object.fromEntries(Object.entries(funcs).filter(([,v])=>Object.keys(v.operations).length).map(([k,v])=>[k,v.operations]))
  const direct=Object.fromEntries(Object.entries(funcs).filter(([,v])=>[...v.calls].some(f=>vector[f])).map(([k,v])=>[k,[...v.calls].filter(f=>vector[f])]))
  const report={name:path,sha256:crypto.createHash('sha256').update(b).digest('hex'),direct,vector}
  const prefix='out/simd/'+require('node:path').basename(path)
  fs.writeFileSync(prefix+'.disasm.json',JSON.stringify(report,null,2))
  fs.writeFileSync(prefix+'.wat',lines.join('\n'))
  console.log(path,Object.fromEntries(Object.entries(vector).map(([k,v])=>[k,Object.values(v).reduce((a,b)=>a+b,0)])))
}
s.disconnect()
