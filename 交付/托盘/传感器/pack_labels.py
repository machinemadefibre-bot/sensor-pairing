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
shape_names={"螺母":"螺帽","直垫片":"垫片"}
def manifest_row(line):
    if line=="-":
        return "","",""
    payload,description=line.split("\t",1)
    shape,_,spec=description.partition("\t")
    return payload,shape_names.get(shape,shape),spec

def encoded(text):
    code=zxingcpp.create_barcode(text,zxingcpp.BarcodeFormat.QRCode,ec_level="M")
    pixels=np.asarray(zxingcpp.write_barcode_to_image(code,add_quiet_zones=False))
    return [''.join("1" if x==0 else "0" for x in row) for row in pixels]
def printed_anchor(pixmap,page,marker):
    # Sample the exact Version 1-H print mask from the 1:1 layout.
    points_per_mm=72/25.4
    ink=layout["anchor_qr"]["ink_mm"]
    rows=[]
    for j in range(21):
        y=page.rect.height/2+(marker["y"]-layout["height_mm"]/2+(j-10)*ink/21)*points_per_mm
        row=[]
        for i in range(21):
            x=page.rect.width/2+(marker["x"]-layout["width_mm"]/2+(i-10)*ink/21)*points_per_mm
            row.append("1" if pixmap.pixel(int(x*pixmap.xres/72),int(y*pixmap.yres/72))[0]<128 else "0")
        rows.append("".join(row))
    return marker["payload"],rows

doc=pymupdf.open(root/"04 托盘标贴与定位图.pdf")
for i,name in enumerate(("front","back")):
    side=layout[name]
    mold=side["mold_code"]
    manifest=Path(os.environ.get(mold+"_CODES",here/(mold+".tsv")))
    entries=manifest.read_text(encoding="utf-8-sig").splitlines()
    records=[manifest_row(line) for line in entries]
    symbols=[(code,encoded(code) if code else []) for code,_,_ in records]
    page=doc[i+2]
    raster=page.get_pixmap(dpi=190)
    # Keep only the phase and slot UV islands. Corners use vector meshes.
    texture=pymupdf.Pixmap(raster.colorspace,raster.irect,False)
    texture.set_dpi(raster.xres,raster.yres)
    texture.clear_with(0)
    def stamp(x,y,w,h):
        x+=page.rect.width*25.4/144-layout['width_mm']/2
        y+=page.rect.height*25.4/144-layout['height_mm']/2
        bounds=pymupdf.Rect(x-w/2-.5,y-h/2-.5,x+w/2+.5,y+h/2+.5)
        texture.copy(raster,(bounds*(raster.xres/25.4)).irect)
    if name=="front":
        for cx in side["col_x"]:
            stamp(cx,21,44,9)
    for slot in side['slots']:
        stamp(slot['x'],slot['y']+(55 if name=="front" else 67),16,5.8)
    texture.save(out/(mold+".png"))
    symbols.extend(printed_anchor(raster,page,m) for m in side["corner_tags"].values())
    data={"symbols":symbols,"parts":[shape for _,shape,_ in records],
          "specs":[spec for _,_,spec in records],
          "page_mm":[round(x*25.4/72) for x in (page.rect.width,page.rect.height)]}
    (out/(mold+".json")).write_text(json.dumps(data),encoding="utf-8")
