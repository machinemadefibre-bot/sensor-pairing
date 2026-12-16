// Recreate only the public 12B fixtures. Check each against the original experiment.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const sharp=require('sharp')
const audit=path.resolve(__dirname,'../../tests/replay')
const {display,create,sequence}=require(path.join(audit,'holdout.cjs'))
const {challenge}=require(path.join(audit,'collision.cjs'))
const {keys,expected,digest}=require(path.join(audit,'replay.cjs'))
const directory=path.resolve(__dirname,'../out/scenes')
const file=name=>path.join(directory,name+(name==='base'?'.png':'.jpg'))
const list=['base',...sequence,'tilt','collision','corner']
const sample=name=>fs.readFileSync(file(name))
module.exports={file,sample,list,digest,keys,expected}

if(require.main===module)(async()=>{
  process.chdir(audit)
  fs.mkdirSync(directory,{recursive:true})
  const reference=name=>JSON.parse(fs.readFileSync(name+'-48dd045a.json'))
  const old=reference('holdout')
  const save=(name,bytes,sha)=>{
    assert.equal(digest(bytes),sha,name)
    fs.writeFileSync(file(name),bytes)
    console.log(name,sha)
  }
  save('base',fs.readFileSync('../../交付/制码工具/样张/12B.png'),old.source)
  const base=await display()
  for(const name of sequence)save(name,await create(name,base),old.cases[name].sha)
  const {rotation,background,quality,image}=reference('tilt')
  save('tilt',await sharp(sample('gradient')).rotate(rotation,{background}).jpeg({quality}).toBuffer(),image)
  for(const name of ['collision','corner'])save(name,await challenge(name==='corner'),reference(name).input)
})().catch(e=>{console.error(e);process.exitCode=1})
