"""GCC component coverage on frozen storage and workbook C, outside either app."""
from pathlib import Path
from hashlib import sha256
import json, os, shutil, subprocess, tempfile
root = Path(__file__).resolve().parents[1]
dest = root/"out/data"
dest.mkdir(exist_ok=True,parents=True)
run = Path(tempfile.mkdtemp(prefix="branches-",dir=dest))
for name in ("storage.c","workbook.c"):
    shutil.copyfile(root/"engine"/name,run/name)
os.chdir(run)
driver = r"""
#include <assert.h>
#include "storage.c"
#include "workbook.c"
static int shouldFail;
void *__real_realloc(void *,size_t);
void *__wrap_realloc(void *take_buffer_byte,
                     size_t bufferLength_byte) {
    if (shouldFail) return NULL;
    return __real_realloc(take_buffer_byte,
                          bufferLength_byte);
}
int main(int argumentCount_elem,
         char **bor_argument_byte) {
 (void)bor_argument_byte;
 struct sheetCell own_cellList[2211] = {0};
 if (argumentCount_elem==1) {
"""
for function,args in (("storage_validate_ledger",4),("storage_validate_cabinet",7),("storage_validate_image",4),("storage_select_commit",4),
                      ("storage_select_cabinet",6),("storage_validate_record",3),("storage_accept_receipt",4),("serialization_should_includePoint",2)):
    for mask in range(1<<args):
        flags=[(mask>>i)&1 for i in range(args)]
        a,b,*rest=flags
        if function=="storage_select_commit":
            prior,pages=rest
            result=prior-2 if a else b*(1+prior*pages)
        elif function=="storage_select_cabinet":
            voltage,locked,moved,installed=rest
            result=locked*moved if a*b*voltage else 2+locked*installed
        elif function=="storage_validate_record":
            result=a*(2*rest[0] if b else 1)
        elif function=="serialization_should_includePoint":
            result=int(a or not b)
        else:
            result=int(all(flags))
        driver+=f" assert({function}({','.join(map(str,flags))}) == {result});\n"
driver+=r"""
 unsigned char *own_buffer_byte=storage_allocate_buffer_give_byte(132000);
 memset(own_buffer_byte,0,132000);
 assert(!storage_encode_pageDelta_byte(own_buffer_byte,512,0));
 assert(!storage_encode_pageDelta_byte(own_buffer_byte,UINT32_MAX,512));
 unsigned char *bor_image_byte=own_buffer_byte+512+storage_get_imageOffset_byte(1024);
 assert(!storage_encode_pageDelta_byte(own_buffer_byte,512,1024));
 bor_image_byte[16]=2;
 bor_image_byte[17]=2;
 assert(!storage_encode_pageDelta_byte(own_buffer_byte,512,1024));
 bor_image_byte[17]=0;
 assert(storage_encode_pageDelta_byte(own_buffer_byte,512,1024)==1060);
 memset(bor_image_byte,0,1024);
 bor_image_byte[16]=2;
 memcpy(own_buffer_byte,bor_image_byte,512);
 assert(storage_encode_pageDelta_byte(own_buffer_byte,512,1024)==544);
 bor_image_byte[16]=4;
 assert(!storage_encode_pageDelta_byte(own_buffer_byte,512,1024));
 assert(!storage_encode_pageDelta_byte(own_buffer_byte,512,1025));
 memset(own_buffer_byte,0,132000);
 own_buffer_byte[65536+storage_get_imageOffset_byte(65536)+17]=1;
 assert(storage_encode_pageDelta_byte(own_buffer_byte,65536,65536)==65568);
 storage_free_buffer(own_buffer_byte);

 for (int fieldIndex_elem=0;fieldIndex_elem<2211;++fieldIndex_elem) own_cellList[fieldIndex_elem]=create_textCell("柜号");
 own_cellList[0]=create_textCell("=x:?/*<>|\t\r\n");
 own_cellList[1]=create_textCell("\"&<>'\x01");
 own_cellList[2]=create_textCell("");
 own_cellList[3]=create_textCell("A😀¢éĀ大于六十六列宽度的测试一二三四五六七八九十一二三四五六七八九十");
 own_cellList[4]=create_textCell("A");
 own_cellList[5]=create_textCell("0010000");
 own_cellList[7]=create_textCell("");
 own_cellList[7].kind=2;
 own_cellList[8]=create_textCell("-123");
 own_cellList[8].kind=1;
 own_cellList[9]=own_cellList[7];
 own_cellList[10]=own_cellList[7];
 own_cellList[11]=create_textCell("");
 own_cellList[12]=create_textCell("+1");
 own_cellList[22]=(struct sheetCell){"\0a",2,0};
 own_cellList[23]=create_textCell("");
 own_cellList[15]=create_textCell("Z");
 own_cellList[17]=create_textCell("");
 own_cellList[17].kind=3;
 own_cellList[20]=own_cellList[7];
 own_cellList[26]=create_textCell("0");
 assert(serialization_should_includePoint(1,0));
 for(int fieldIndex_elem=0;fieldIndex_elem<3;++fieldIndex_elem) {
    assert(serialization_get_plan_bor_byte(fieldIndex_elem,1));
    assert(serialization_get_plan_bor_byte(fieldIndex_elem,2));
    assert(serialization_encode_fileName(fieldIndex_elem,1,own_cellList));
    assert(serialization_encode_fileName(fieldIndex_elem,2,own_cellList));
    assert(serialization_encode_sheet_byte(fieldIndex_elem,0,own_cellList,fieldIndex_elem==2?20:2211)!=UINT32_MAX);
    assert(serialization_get_outputLength_byte()>0 && serialization_get_output_bor_byte());
 }
 assert(!serialization_encode_sheet_byte(0,1,own_cellList,2211));
 assert(serialization_encode_sheet_byte(3,0,own_cellList,0)==UINT32_MAX);
 assert(serialization_encode_sheet_byte(1,0,own_cellList,1)==UINT32_MAX);
 assert(serialization_encode_fileName(0,1,own_cellList+22));
 serialization_release_workbook();
 return 0;
 }
 /* One written byte plus UINT32_MAX is unrepresentable. The size check
    must fail before touching the absent source or asking for allocation. */
 append_byte(&output,"x",1);
 append_byte(&output,NULL,UINT32_MAX);
 assert(output.isFailed);
 serialization_release_workbook();
 shouldFail=1;
 assert(!serialization_get_plan_bor_byte(0,1));
 serialization_release_workbook();
 assert(serialization_encode_sheet_byte(0,1,own_cellList,11)==UINT32_MAX);
 serialization_release_workbook();
 return 0;
}
"""
Path("component.c").write_text(driver,encoding="utf8")
flags = ["gcc","-std=c11","-Wall","-Wextra","-Werror","-O0","--coverage","-c","component.c"]
subprocess.run(flags,check=True)
link = ["gcc","--coverage","component.o","-Wl,--wrap=realloc","-o","run.exe"]
subprocess.run(link,check=True)
profiles = {}
for name,args in (("component",[]),("resource",["fail"])):
    Path(name).mkdir()
    shutil.copyfile("component.gcno",name+"/component.gcno")
    subprocess.run([str(run/"run.exe"),*args],check=True,
                   env=dict(os.environ,GCOV_PREFIX=name,GCOV_PREFIX_STRIP="99"))
    doc = json.loads(subprocess.check_output(["gcov","-j","-b","-c","-t",name+"/component.gcno"]))
    Path(name+"/profile.json").write_text(json.dumps(doc))
    profiles[name] = {Path(u["file"]).name:{(l["line_number"],i):a["count"]
        for l in u["lines"] for i,a in enumerate(l["branches"])} for u in doc["files"]}
manifest = {p:sha256(Path(p).read_bytes()).hexdigest() for p in
    ("storage.c","workbook.c","component.c","component.o","component.gcno","component/component.gcda","resource/component.gcda")}
Path("manifest.json").write_text(json.dumps(dict(flags=flags,link=link,files=manifest),indent=2))
for name in ("storage.c","workbook.c"):
    component,resource = (p[name] for p in profiles.values())
    assert component.keys()==resource.keys()
    unseen = [i for i,n in component.items() if not n and not resource[i]]
    print(name,"component",sum(bool(n) for n in component.values()),"resource",sum(bool(n) for n in resource.values()),
          "union",len(component)-len(unseen),"/",len(component),"unseen",unseen)
print(run)
