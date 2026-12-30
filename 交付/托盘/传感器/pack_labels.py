"""Convert the separate front and rear manifests and two print layouts for Blender."""
import json, os
from pathlib import Path
import numpy as np
import pymupdf
import zxingcpp

here=Path(__file__).resolve().parent
root=here.parent
out=Path(os.environ["TRAY_CACHE"])
out.mkdir(exist_ok=True,parents=True)
layout=json.loads((root/"layout.json").read_text(encoding="utf-8"))
def encoded(text):
    code=zxingcpp.create_barcode(text,zxingcpp.BarcodeFormat.QRCode,ec_level="M")
    pixels=np.asarray(zxingcpp.write_barcode_to_image(code,add_quiet_zones=False))
    return [''.join("1" if x==0 else "0" for x in row) for row in pixels]
doc=pymupdf.open(root/"04 托盘标贴与定位图.pdf")
for i,name in enumerate(("front","back")):
    side=layout[name]
    mold=side["mold_code"]
    manifest=Path(os.environ.get(mold+"_CODES",here/(mold+".tsv")))
    entries=manifest.read_text(encoding="utf-8-sig").splitlines()
    records=[line.split("\t") if line!="-" else ("","") for line in entries]
    codes=[code for code,shape in records]+[marker["payload"] for marker in side["corner_tags"].values()]
    page=doc[i+2]
    page.get_pixmap(dpi=190).save(out/(mold+".png"))
    data={"symbols":[(s,encoded(s) if s else []) for s in codes],"parts":[shape for code,shape in records],
          "page_mm":[round(x*25.4/72) for x in (page.rect.width,page.rect.height)]}
    (out/(mold+".json")).write_text(json.dumps(data),encoding="utf-8")
