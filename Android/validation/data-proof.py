"""Run from Android with Python 3, GCC/gcov and CBMC. No shipped test hooks."""
from pathlib import Path
import hashlib, json, os, shutil, subprocess, tempfile

root = Path(__file__).resolve().parents[1]
dest = root / "out/data"
dest.mkdir(exist_ok=True,parents=True)
run = Path(tempfile.mkdtemp(prefix="verify-",dir=dest))
for name in ("storage.c","workbook.c"):
    shutil.copyfile(root/"engine"/name,run/name)
os.chdir(run)
source = Path("storage.c").read_text(encoding="utf8")
policy = source[source.index("int storage_validate_ledger"):source.index("void *storage_allocate_buffer_give_byte")]
offset = source[source.index("uint32_t storage_get_imageOffset_byte"):source.index("/* Caller owns")]
# A loop step with arbitrary current offset and number of prior changed pages.
# The prefix may contain every prior page. 512 is the least valid page size.
proof = "typedef unsigned int uint32_t;\n"+policy+offset+"""
int main(void) {
  unsigned int inputLength_byte, pageLength_byte, pageBegin_byte, changedPageCount_page, flagMask_bit;
  __CPROVER_havoc_object(&inputLength_byte);
  __CPROVER_havoc_object(&pageLength_byte);
  __CPROVER_havoc_object(&pageBegin_byte);
  __CPROVER_havoc_object(&changedPageCount_page);
  __CPROVER_havoc_object(&flagMask_bit);
  unsigned int inputGap_byte = storage_get_imageOffset_byte(inputLength_byte);
  __CPROVER_assume(pageLength_byte >= 512 && pageLength_byte <= 65536);
  __CPROVER_assume(pageBegin_byte <= inputLength_byte && pageLength_byte <= inputLength_byte - pageBegin_byte);
  __CPROVER_assume(inputGap_byte <= 0xffffffffu - inputLength_byte);
  __CPROVER_assume(changedPageCount_page <= pageBegin_byte/512);
  unsigned int packetEnd_byte = 24 + pageBegin_byte + 4*changedPageCount_page + 4 + pageLength_byte;
  __CPROVER_assert(packetEnd_byte + 4 <= inputGap_byte + pageBegin_byte + pageLength_byte, "packet and CRC stop before unread input");
  unsigned int commitAction = storage_select_commit(flagMask_bit&1,flagMask_bit&2,flagMask_bit&4,flagMask_bit&8);
  __CPROVER_assert((commitAction==2) == ((flagMask_bit&15)==14), "delta requires previous, commit, change and bridge");
  __CPROVER_assert((commitAction == (unsigned)-1) == ((flagMask_bit&5)==5), "restore only on failed edit");
  __CPROVER_assert((commitAction == (unsigned)-2) == ((flagMask_bit&5)==1), "failed creation aborts");
  __CPROVER_assert((commitAction == 0) == ((flagMask_bit&3)==0), "unchanged ledger not republished");
  __CPROVER_assert(storage_accept_receipt(flagMask_bit&1,flagMask_bit&2,flagMask_bit&4,flagMask_bit&8) == ((flagMask_bit&15)==15), "all receipt fields must agree");
  return 0;
}
"""
Path("proof.c").write_text(proof,encoding="utf8")
for key,options in (("reach",["--cover","location"]),("proof",["--unwinding-assertions","--unsigned-overflow-check","--trace"])):
    with open(key+".txt","wb") as output:
        subprocess.run(["cbmc","proof.c","--32","--gcc","--unwind","1",*options],stdout=output,stderr=subprocess.STDOUT,check=True)
    print(Path(key+".txt").read_text(errors="replace").splitlines()[-1])
print(run)
