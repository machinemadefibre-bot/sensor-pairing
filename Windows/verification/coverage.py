"""Count true branch directions from GCC's JSON on a single clean build."""
from pathlib import Path
import json,subprocess,sys
d=Path(sys.argv[1])
total=hit=0
results={}
for obj in sorted(d.glob("*.gcno")):
 data=json.loads(subprocess.check_output(["gcov","-b","-c","-j","-t","-o",str(d),f"src/{obj.stem}.c"]))
 for f in data["files"]:
  if not f["file"].startswith("src/"):continue
  a=b=0
  for l in f['lines']:
   for i,edge in enumerate(l['branches']):
    key=f"{obj.stem}|{f['file']}|{l.get('function_name','')}|{l['line_number']}|{i}"
    assert key not in results,key
    results[key]=edge['count']
    b+=1
    a+=int(edge['count']>0)
  print(obj.stem,f['file'],a,b)
  total+=b;hit+=a
# No branch direction is excluded as unreachable. Both metrics use the raw denominator.
print(hit,total,round(100*hit/total,2))
print("Observed:",hit,"Proved unreachable: 0 Unknown:",total-hit)
if '--check' in sys.argv and (not total or 10*hit < 9*total):
 raise SystemExit("Branch coverage below 90%")
(d/'directions.json').write_text(json.dumps(results,indent=1),'utf-8')
