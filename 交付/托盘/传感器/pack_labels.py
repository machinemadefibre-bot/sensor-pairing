"""Prepare an exact, scale-free code matrix for each body and the four cabinet markers."""
import json, os
from pathlib import Path
import numpy as np
import pymupdf
import zxingcpp

root=Path(__file__).resolve().parent.parent
out=Path(os.environ["TRAY_CACHE"])
manifest=Path(os.environ.get("TRAY_CODES",root.parent/"项目制码数据"/"东厂区"/"AH01.txt"))
codes=manifest.read_text(encoding="utf-8-sig").splitlines()
layout=json.loads((root/"layout.json").read_text(encoding="utf-8"))
kind=os.environ.get("TRAY_TYPE","KYN28")
codes=[s for s in codes if s and not s.startswith('YT|GW|')]
codes.extend(f"V3:{key}:{len(kind.encode())}:{kind}" for key in layout["corner_tags"])
def encoded(text):
    code=zxingcpp.create_barcode(text,zxingcpp.BarcodeFormat.QRCode,ec_level="M")
    pixels=np.asarray(zxingcpp.write_barcode_to_image(code,add_quiet_zones=False))
    return [''.join("1" if x==0 else "0" for x in row) for row in pixels]
doc=pymupdf.open(root/"04 托盘标贴与定位图.pdf")
page=doc[1]
page.get_pixmap(dpi=240).save(out/"labels.png")
data={"symbols":[(s,encoded(s)) for s in codes], "page_mm":[round(x*25.4/72) for x in (page.rect.width,page.rect.height)]}
(out/"panel.json").write_text(json.dumps(data),encoding="utf-8")
