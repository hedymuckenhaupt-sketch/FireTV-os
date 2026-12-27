import numpy as np,cv2
from PIL import Image
A='../../app/src/main/assets/bg/';P=('day','gold','dusk','night','dawn')
R=lambda n:np.fromfile(n+'.raw',np.uint8).reshape(1080,1920,4)
for p in P:
    for s in('berg','berlin','blatt'):Image.fromarray(R(f'{s}_{p}')).save(A+f'{s}_{p}.webp',quality=86,alpha_quality=90,method=5)
    b=R(f'blattbg_{p}')[...,:3];b=cv2.GaussianBlur(b,(0,0),3);Image.fromarray(cv2.resize(b,(960,540),interpolation=cv2.INTER_AREA)).save(A+f'blattbg_{p}.jpg',quality=88)
rg=np.random.default_rng(5)
def noise(w,h,gx,gy,oc,g=.55):
    o=np.zeros((h,w),np.float32);a=1;s=0
    for i in range(oc):
        n=rg.random((gy+3,gx),np.float32);n=np.hstack([n[:,-2:],n,n[:,:3]]);sx=w/gx;sy=h/gy
        X,Y=np.meshgrid(np.arange(w,dtype=np.float32)/sx+2,np.arange(h,dtype=np.float32)/sy+1)
        o+=a*cv2.remap(n,X,Y,cv2.INTER_CUBIC,borderMode=cv2.BORDER_REPLICATE);s+=a;a*=g;gx*=2;gy*=2
    return o/s
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
def cloud(fn,w,h,gx,gy,lo,hi,mx):
    n=noise(w,h,gx,gy,7);y=np.linspace(0,1,h)[:,None];env=np.sin(np.pi*y)**.8
    d=ss(lo,hi,n*(.72+.28*env)-.10*(1-env));d*=ss(0,.18,y)*ss(0,.25,1-y)
    up=np.roll(cv2.GaussianBlur(n,(0,0),4),9,0);l=np.clip(.80+(cv2.GaussianBlur(n,(0,0),2)-up)*3.2,.52,1)
    im=np.zeros((h,w,4),np.uint8);im[...,:3]=(l*255)[...,None];im[...,3]=d*mx*255
    Image.fromarray(im).save(A+fn,quality=80,alpha_quality=85,method=5)
cloud('wolken1.webp',1920,400,5,2,.44,.72,.92);cloud('wolken2.webp',1920,260,3,5,.46,.80,.6);cloud('nebel.webp',1280,180,4,1,.36,.78,.85)
