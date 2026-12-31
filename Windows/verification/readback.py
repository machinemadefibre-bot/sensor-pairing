"""Read actual codes, sizes, stamp margins and calibration with PDFium and ZXing."""
from pathlib import Path
import sys
from PIL import Image
import pypdfium2 as pdf,numpy as np,zxingcpp as z
base=Path(sys.argv[1]) if len(sys.argv)>1 else Path('../交付/制码工具/样张')
mold=['MOLD|12P_V1|'+k for k in ['TL','TR','BR','BL']]
forms=dict(line.split('\t') for line in (base/'12B-贴纸.tsv').read_text('utf-8-sig').splitlines())
tag=(base/'12B.txt').read_text('utf-8-sig').splitlines()
for name in ('定位码','设备码','12B'):
 for ext in ['pdf','png']:
  tray=name=='12B' and ext=='png'
  expected=mold if name=='定位码' else tag if name=='设备码' else mold+tag
  f=base/(name+'.'+ext)
  if tray and len(sys.argv)>2:f=Path(sys.argv[2]).parent/f.name
  w,h=(430,512) if tray else (210,297)
  if ext=='pdf':
   if name=='12B':f=Path(sys.argv[2]) if len(sys.argv)>2 else base/'12B-贴纸.pdf'
   d=pdf.PdfDocument(f);p=d[0]
   assert len(d)==1 and np.allclose(p.get_size(),(w*72/25.4,h*72/25.4))
   im=p.render(scale=25.4*10/72).to_pil()
  else:
   im=Image.open(f)
   assert im.size==(w*(10 if tray else 16),h*(10 if tray else 16))
  ppm=im.width/w
  decoded=z.read_barcodes(im,formats=z.QRCode)
  assert sorted(i.text for i in decoded)==sorted(expected),(name,ext,len(decoded))
  gray=np.array(im.convert('L'))
  if tray:
   spots=[(21,21),(409,21),(409,491),(21,491)]+[(x,y) for y in [85,199,313,427] for x in [73,215,357]]
   centers=spots
  else:
   if name=='12B':
    centers=[(30,169),(180,169),(180,251),(30,251)]+[(x,y) for y in [21,47,73,99] for x in [28,91,154]]
   elif name=='定位码':centers=[(30,29),(180,29),(180,239),(30,239)]
   else:centers=[(29+38*(i%5),27+39*(i//5)) for i in range(len(expected))]
   line=np.where(gray[round(279.8*ppm):round(280.4*ppm)].min(axis=0)<150)[0]
   assert abs((line[-1]-line[0]+1)/ppm-50)<.25
  for i in decoded:
   x,y=centers[expected.index(i.text)]
   a,b=i.position.top_left,i.position.bottom_right
   assert np.allclose(np.array([a.x+b.x,a.y+b.y])/(2*ppm),(x,y),atol=.20)
   ink,cut=(18,26) if i.text in mold else (5.56,6.56) if forms[i.text]=='卡扣' else (10,14)
   assert abs((b.x-a.x)/ppm-ink)<.31 and abs((b.y-a.y)/ppm-ink)<.31
   cx,cy=round(x*ppm),round(y*ppm)
   pad=round(cut/2*ppm)-1
   crop=gray[cy-pad:cy+pad,cx-pad:cx+pad].copy()
   edge=pad-round(ink/2*ppm)-2
   crop[edge:-edge,edge:-edge]=255
   assert crop.min()>245,(f.name,i.text)
   if not tray:
    for dx in (-1,1):
     for dy in (-1,1):
      u,v=round((x+dx*cut/2)*ppm),round((y+dy*(cut/2+1.5))*ppm)
      assert gray[v-3:v+3,u-2:u+2].min()<120
    if i.text not in mold:
     assert gray[round((y+11)*ppm):round((y+15)*ppm),cx-10*int(ppm):cx+10*int(ppm)].min()<110
  print(f.name,len(decoded),'OK')
for f in (base/'分盘与自定义').glob('*.png'):
 lines=f.with_suffix('.txt').read_text('utf8').splitlines()
 prefix={'3B':'YT|S3|','CUSTOM':'','15-2':'YT|S2|','18-2':'YT|S2|'}[f.stem]
 seen=z.read_barcodes(Image.open(f),formats=z.QRCode)
 assert sorted(q.text for q in seen)==sorted(mold+[prefix+s for s in lines if s!='-'])
 assert all(abs(q.position.top_right.x-q.position.top_left.x-(180 if q.text in mold else 100))<=2 for q in seen)
 print(f.name,len(seen),'OK')

if len(sys.argv)>2:
 for face,prefix in [('front','MF'),('back','MB')]:
  with Image.open(Path(sys.argv[2]).parent/(face+'.png')) as image:
   if face=='front':
    for y in (140,254,368,482): assert image.getpixel((3958,y*10))[:3]==(255,255,255)
   if face=='back':
    header=image.crop((0,350,image.width,430)).convert('RGB')
    assert all(lo==hi for lo,hi in header.getextrema()),'unexpected back phase strip'
   symbols=z.read_barcodes(image,formats=z.QRCode)
   expected=(base/('FRONT16.txt' if face=='front' else 'BACK24.txt')).read_text('utf-8-sig').splitlines()
   assert sorted(x.text for x in symbols if not x.text.startswith(prefix))==sorted(expected)
   corners=[x for x in symbols if x.text.startswith(prefix)]
   assert {x.text for x in corners}=={prefix+k for k in ('TL','TR','BR','BL')}
   assert all(x.extra['Version']=='1' and x.ec_level=='H' and
              abs(x.position.top_right.x-x.position.top_left.x-180)<=1 for x in corners)
   print(face,'V1 H 18 mm OK')
