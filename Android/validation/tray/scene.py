from pathlib import Path
import math,struct,sys

from PIL import Image,ImageDraw,ImageOps
import qrcode
out=Path('out/tray')
out.mkdir(exist_ok=True,parents=True)
base=Image.open(sys.argv[1]).convert('L')
def save(name,im):
    (out/(name+'.gray')).write_bytes(struct.pack('<II',*im.size)+im.tobytes())
def mask(im,bits):
    im=im.copy()
    for i,(x,y) in enumerate([(210,210),(4090,210),(4090,4910),(210,4910)]):
        if bits>>i&1: ImageDraw.Draw(im).rectangle((x-130,y-130,x+130,y+130),fill=255)
    return im
def warp(frame,deg):
    t=math.radians(deg)
    c=math.cos(t)
    s=math.sin(t)/5120
    d=c/(1+2150*abs(s))+2150*s  # pull back to keep the near edge in frame
    a=((1-2150*s)/d,0,2150-2150/d,-2560*s/d,c/d,2560-2560*c/d,-s/d,0)
    return frame.transform(frame.size,Image.Transform.PERSPECTIVE,a,Image.Resampling.BICUBIC,fillcolor=255)

def stamp(im,text,i):
    x,y=[(210,210),(4090,210),(4090,4910),(210,4910)][i]
    qr=qrcode.QRCode(border=0,version=3)
    qr.add_data(text.encode(),optimize=0)
    im.paste(qr.make_image().convert('L').resize((200,200),Image.Resampling.NEAREST),(x-100,y-100))
    return qr.version
def tagged(im,body):
    im=mask(im,15)
    for i,pos in enumerate(['TL','TR','BR','BL']):
        stamp(im,'V3:'+pos+':'+body,i)
    return im
base=tagged(base,'5:KYN28')
save('full',base)
for i in range(4):
    partial=mask(base,1<<i)
    save('miss'+str(i),partial)
    save('warp'+str(i),warp(partial,30 if i%2 else -30).rotate(90*i,expand=True))
save('two',mask(base,3))
save('mirror',ImageOps.mirror(base))
save('single',base.crop((50,50,370,370)))
body='5:KYN28factory=East;room=01;serial=20261216-00000001'
extended=tagged(base,body)
save('long',extended)
save('longSingle',extended.crop((50,50,370,370)))
save('longWarp',warp(mask(extended,4),30).rotate(90,expand=True))
for name,text in [('mixed','V3:TL:'+body+'X'),('collision','V1:TL:'+body),('old','MOLD|12P_V1|TL'),('duplicate','V3:TR:'+body),('invalid','V12:TT:AH01')]:
    im=mask(extended,1)
    stamp(im,text,0)
    save(name,im)
im=mask(base,15)
for i,pos in enumerate(['TL','TR','BR','BL']):
    v=stamp(im,'V3:'+pos+':4:柜A'+'附加:\x1dabc'*14,i)
print('stress QR version',v)
save('stress',im)
save('stressSingle',im.crop((50,50,370,370)))
