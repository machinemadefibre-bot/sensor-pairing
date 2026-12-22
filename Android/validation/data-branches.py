"""GCC component coverage on frozen storage and workbook C, outside either app."""
from pathlib import Path
from hashlib import sha256
import json, os, shutil, subprocess, tempfile
root = Path(__file__).resolve().parents[1]
dest = root/"out/data"
dest.mkdir(exist_ok=True,parents=True)
run = Path(tempfile.mkdtemp(prefix="branches-",dir=dest))
for name in ("storage.c","workbook.c","storage.exports","workbook.exports"):
    shutil.copyfile(root/"engine"/name,run/name)
os.chdir(run)
exports = {name.split("_")[7]:name for unit in ("storage","workbook")
           for name in Path(unit+".exports").read_text().split()}
exports["readOutput"] = next(n for n in Path("workbook.exports").read_text().split() if "functionPtr" in n and "Output" in n)
exports["size"] = next(n for n in Path("workbook.exports").read_text().split() if "function_length" in n)
driver = r"""
#include <assert.h>
#include "storage.c"
#include "workbook.c"
static int internal_validation_callerThread_x_int_value_flag_fail_x;
void *__real_realloc(void *,size_t);
void *__wrap_realloc(void *parameter_validation_callerThread_taken_void_ptr_input_value_byte,
                     size_t parameter_validation_callerThread_x_sizeT_value_length_size_byte) {
    if (internal_validation_callerThread_x_int_value_flag_fail_x) return NULL;
    return __real_realloc(parameter_validation_callerThread_taken_void_ptr_input_value_byte,
                          parameter_validation_callerThread_x_sizeT_value_length_size_byte);
}
int main(int parameter_validation_callerThread_x_int_value_count_argument_element,
         char **parameter_validation_callerThread_borrowed_char_ptrPtr_input_argument_x) {
 (void)parameter_validation_callerThread_borrowed_char_ptrPtr_input_argument_x;
 struct tag_serialization_callerThread_x_structCell_x_x_cell_x $cells[2211] = {0};
 if (parameter_validation_callerThread_x_int_value_count_argument_element==1) {
"""
for function,args in (("validateLedger",4),("validateCabinet",7),("validateImage",4),("selectCommit",4),
                      ("selectCabinet",6),("validateRecord",3),("acceptReceipt",4),("includePoint",2)):
    for mask in range(1<<args):
        flags=[(mask>>i)&1 for i in range(args)]
        a,b,*rest=flags
        if function=="selectCommit":
            prior,pages=rest
            result=prior-2 if a else b*(1+prior*pages)
        elif function=="selectCabinet":
            voltage,locked,moved,installed=rest
            result=locked*moved if a*b*voltage else 2+locked*installed
        elif function=="validateRecord":
            result=a*(2*rest[0] if b else 1)
        elif function=="includePoint":
            result=int(a or not b)
        else:
            result=int(all(flags))
        driver+=f" assert({exports[function]}({','.join(map(str,flags))}) == {result});\n"
driver+=r"""
 unsigned char *$buffer=@allocateBuffer(132000);
 memset($buffer,0,132000);
 assert(!@encodePageDelta($buffer,512,0));
 assert(!@encodePageDelta($buffer,UINT32_MAX,512));
 unsigned char *$image=$buffer+512+@acquireImage(1024);
 assert(!@encodePageDelta($buffer,512,1024));
 $image[16]=2;
 $image[17]=2;
 assert(!@encodePageDelta($buffer,512,1024));
 $image[17]=0;
 assert(@encodePageDelta($buffer,512,1024)==1060);
 memset($image,0,1024);
 $image[16]=2;
 memcpy($buffer,$image,512);
 assert(@encodePageDelta($buffer,512,1024)==544);
 $image[16]=4;
 assert(!@encodePageDelta($buffer,512,1024));
 assert(!@encodePageDelta($buffer,512,1025));
 memset($buffer,0,132000);
 $buffer[65536+@acquireImage(65536)+17]=1;
 assert(@encodePageDelta($buffer,65536,65536)==65568);
 @deallocateBuffer($buffer);

 for (int $i=0;$i<2211;++$i) $cells[$i]=@literal("柜号");
 $cells[0]=@literal("=x:?/*<>|\t\r\n");
 $cells[1]=@literal("\"&<>'\x01");
 $cells[2]=@literal("");
 $cells[3]=@literal("A😀¢éĀ大于六十六列宽度的测试一二三四五六七八九十一二三四五六七八九十");
 $cells[4]=@literal("A");
 $cells[5]=@literal("0010000");
 $cells[7]=@literal("");
 $cells[7].member_serialization_callerThread_x_uint32T_value_input_kind_x=2;
 $cells[8]=@literal("-123");
 $cells[8].member_serialization_callerThread_x_uint32T_value_input_kind_x=1;
 $cells[9]=$cells[7];
 $cells[10]=$cells[7];
 $cells[11]=@literal("");
 $cells[12]=@literal("+1");
 $cells[22]=(struct tag_serialization_callerThread_x_structCell_x_x_cell_x){"\0a",2,0};
 $cells[23]=@literal("");
 $cells[15]=@literal("Z");
 $cells[17]=@literal("");
 $cells[17].member_serialization_callerThread_x_uint32T_value_input_kind_x=3;
 $cells[20]=$cells[7];
 $cells[26]=@literal("0");
 assert(@includePoint(1,0));
 for(int $i=0;$i<3;++$i) {
    assert(@acquirePlan($i,1));
    assert(@acquirePlan($i,2));
    assert(@encodeFileName($i,1,$cells));
    assert(@encodeFileName($i,2,$cells));
    assert(@encodeSheet($i,0,$cells,$i==2?20:2211)!=UINT32_MAX);
    assert(@size()>0 && @readOutput());
 }
 assert(!@encodeSheet(0,1,$cells,2211));
 assert(@encodeSheet(3,0,$cells,0)==UINT32_MAX);
 assert(@encodeSheet(1,0,$cells,1)==UINT32_MAX);
 assert(@encodeFileName(0,1,$cells+22));
 @releaseWorkbook();
 return 0;
 }
 /* One written byte plus UINT32_MAX is unrepresentable. The size check
    must fail before touching the absent source or asking for allocation. */
 @append(&@output,"x",1);
 @append(&@output,NULL,UINT32_MAX);
 assert(@output.member_serialization_callerThread_x_int_value_flag_failed_x);
 @releaseWorkbook();
 internal_validation_callerThread_x_int_value_flag_fail_x=1;
 assert(!@acquirePlan(0,1));
 @releaseWorkbook();
 assert(@encodeSheet(0,1,$cells,11)==UINT32_MAX);
 @releaseWorkbook();
 return 0;
}
"""
exports["append"]="internal_serialization_callerThread_x_void_function_x_append_x"
exports["output"]="internal_serialization_callerThread_owned_structWriter_value_state_output_x"
exports["literal"]="internal_serialization_callerThread_borrowed_structCell_function_result_literal_x"
for key in sorted(exports,key=len,reverse=True):
    driver=driver.replace("@"+key,exports[key])
for short,long in {"buffer":"owned_unsignedChar_ptr_state_buffer_byte","image":"borrowed_unsignedChar_ptr_state_image_byte",
                   "i":"x_int_value_index_field_element","cells":"owned_structCell_array2211_input_cell_x"}.items():
    driver=driver.replace("$"+short,"local_validation_callerThread_"+long)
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
