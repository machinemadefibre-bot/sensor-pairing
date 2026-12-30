"""Run from Android with Python 3, GCC/gcov and CBMC. No shipped test hooks."""
from pathlib import Path
import hashlib, json, os, shutil, subprocess, tempfile

root = Path(__file__).resolve().parents[1]
dest = root / "out/data"
dest.mkdir(exist_ok=True,parents=True)
run = Path(tempfile.mkdtemp(prefix="verify-",dir=dest))
for name in ("storage.c","workbook.c","storage.exports","workbook.exports"):
    shutil.copyfile(root/"engine"/name,run/name)
os.chdir(run)
exports = {name.split("_")[7]:name for unit in ("storage","workbook")
           for name in Path(unit+".exports").read_text().split()}
def symbol(name):
    return exports[name]
source = Path("storage.c").read_text(encoding="utf8")
policy = source[source.index("int external_"):source.index("void *external_")]
offset = source[source.index("uint32_t "+symbol("acquireImage")):source.index("/* Caller owns")]
# A loop step with arbitrary current offset and number of prior changed pages.
# The prefix may contain every prior page. 512 is the least valid page size.
proof = "typedef unsigned int uint32_t;\n"+policy+offset+"""
int main(void) {
  unsigned int $length, $page, $begin, $changed, $mask;
  __CPROVER_havoc_object(&$length);
  __CPROVER_havoc_object(&$page);
  __CPROVER_havoc_object(&$begin);
  __CPROVER_havoc_object(&$changed);
  __CPROVER_havoc_object(&$mask);
  unsigned int $gap = @acquireImage($length);
  __CPROVER_assume($page >= 512 && $page <= 65536);
  __CPROVER_assume($begin <= $length && $page <= $length - $begin);
  __CPROVER_assume($gap <= 0xffffffffu - $length);
  __CPROVER_assume($changed <= $begin/512);
  unsigned int $end = 24 + $begin + 4*$changed + 4 + $page;
  __CPROVER_assert($end + 4 <= $gap + $begin + $page, "packet and CRC stop before unread input");
  unsigned int $action = @selectCommit($mask&1,$mask&2,$mask&4,$mask&8);
  __CPROVER_assert(($action==2) == (($mask&15)==14), "delta requires previous, commit, change and bridge");
  __CPROVER_assert(($action == (unsigned)-1) == (($mask&5)==5), "restore only on failed edit");
  __CPROVER_assert(($action == (unsigned)-2) == (($mask&5)==1), "failed creation aborts");
  __CPROVER_assert(($action == 0) == (($mask&3)==0), "unchanged ledger not republished");
  __CPROVER_assert(@acceptReceipt($mask&1,$mask&2,$mask&4,$mask&8) == (($mask&15)==15), "all receipt fields must agree");
  return 0;
}
"""
for name in ("acquireImage","selectCommit","acceptReceipt"):
    proof=proof.replace("@"+name,symbol(name))
for var,field in {
    "length":"len_input_byte", "page":"len_page_byte", "begin":"off_pageBegin_byte",
    "changed":"cnt_changedPage_page", "mask":"in_flagMask_bit", "end":"off_packetEnd_byte",
    "gap":"len_inputGap_byte", "action":"res_commitAction_x"
}.items():
    proof=proof.replace("$"+var,"loc_proofStorage_call_x_uint_val_"+field)
Path("proof.c").write_text(proof,encoding="utf8")
for key,options in (("reach",["--cover","location"]),("proof",["--unwinding-assertions","--unsigned-overflow-check","--trace"])):
    with open(key+".txt","wb") as output:
        subprocess.run(["cbmc","proof.c","--32","--gcc","--unwind","1",*options],stdout=output,stderr=subprocess.STDOUT,check=True)
    print(Path(key+".txt").read_text(errors="replace").splitlines()[-1])
print(run)
