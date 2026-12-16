from pathlib import Path
import math,struct,sys

from PIL import Image,ImageDraw,ImageOps
import qrcode
out=Path('out/tray')
out.mkdir(exist_ok=True,parents=True)
base=Image.open('../Windows/build/AH01.png').convert('L')
def save(name,im):
    (out/(name+'.gray')).write_bytes(struct.pack('<II',*im.size)+im.tobytes())
def mask(im,bits):
    im=im.copy()
    for i,(x,y) in enumerate([(410,510),(2590,510),(2590,3490),(410,3490)]):
        if bits>>i&1: ImageDraw.Draw(im).rectangle((x-130,y-130,x+130,y+130),fill=255)
    return im
def warp(frame,deg):
    t=math.radians(deg)
    c=math.cos(t)
    s=math.sin(t)/4000
    d=c+1500*s
    a=((1-1500*s)/d,0,1500-1500/d,-2000*s/d,c/d,2000-2000*c/d,-s/d,0)
    return frame.transform(frame.size,Image.Transform.PERSPECTIVE,a,Image.Resampling.BICUBIC,fillcolor=255)
def reduced(im):return im.resize((1500,2000),Image.Resampling.LANCZOS)
save('full',reduced(base))
for i in range(4):
    partial=mask(base,1<<i)
    save('miss'+str(i),reduced(partial))
    save('warp'+str(i),reduced(warp(partial,30 if i%2 else -30)).rotate(90*i,expand=True))
save('two',reduced(mask(base,3)))
save('mirror',ImageOps.mirror(reduced(base)))
save('single',base.crop((250,350,570,670)))
extended=Image.open('../Windows/build/AH01-long.png').convert('L')
save('long',extended)
save('longSingle',extended.crop((250,350,570,670)))
save('longWarp',warp(mask(extended,4),30).rotate(90,expand=True))
def stamp(im,text,i):
    x,y=[(410,510),(2590,510),(2590,3490),(410,3490)][i]
    qr=qrcode.QRCode(border=0,version=3)
    qr.add_data(text.encode(),optimize=0)
    im.paste(qr.make_image().convert('L').resize((200,200),Image.Resampling.NEAREST),(x-100,y-100))
    return qr.version
body='4:AH01factory=East;room=01;serial=20261216-00000001'
for name,text in [('mixed','V2:TL:'+body+'X'),('collision','V1:TL:'+body),('old','MOLD|12P_V1|TL'),('duplicate','V2:TR:'+body),('invalid','V12:TT:AH01')]:
    im=mask(extended,1)
    stamp(im,text,0)
    save(name,reduced(im))
im=mask(base,15)
for i,pos in enumerate(['TL','TR','BR','BL']):
    v=stamp(im,'V2:'+pos+':4:柜A'+'附加:\x1dabc'*14,i)
print('stress QR version',v)
save('stress',im)
save('stressSingle',im.crop((250,350,570,670)))


for name,im in [('AH01',base),('AH01-long',extended)]:
    (out.parent/(name+'.rgba')).write_bytes(im.convert('RGBA').tobytes())
