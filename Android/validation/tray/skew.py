from pathlib import Path
import sys,numpy as np

from PIL import Image

new=Path('../Windows/build')
dst=Path('out/skew22')
dst.mkdir(exist_ok=True,parents=True)
for key,f in [('test','AH01'),('long','AH01-long'),('utf','中文Q')]:
 src=Image.open((new/(f+'.png'))).convert('L')
 for kind in ('direct','two'):
  for k,(x,y) in enumerate([(210,210),(4090,210),(4090,4910),(210,4910)]):
   im=src.copy()
   im.paste(255,(x-135,y-135,x+135,y+135))
   H=np.array([[1,.055,32],[.045,.98,55],[.00011,.000042,1]])
   T=np.linalg.inv(H)
   if kind=='two':im=im.resize((1200,1600))
   else:T=np.diag([src.width/1200,src.height/1600,1])@T
   im=im.transform((1200,1600),Image.Transform.PERSPECTIVE,(T/T[2,2]).flatten()[:8],Image.Resampling.BICUBIC,fillcolor=255)
   (dst/(key+kind+str(k))).write_bytes(im.tobytes())

