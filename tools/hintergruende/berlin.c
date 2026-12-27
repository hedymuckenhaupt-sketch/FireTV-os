#include "common.h"
#define TX 416.f
#define TZ 1750.f
#define DX 74.f
#define DZ 1150.f
#define CS 46.f
static float cyl(V p,float r,float y0,float y1){float d=sqrtf(p.x*p.x+p.z*p.z)-r,e=fmaxf(y0-p.y,p.y-y1);return fminf(fmaxf(d,e),0)+sqrtf(fmaxf(d,0)*fmaxf(d,0)+fmaxf(e,0)*fmaxf(e,0));}
static float cone(V p,float r0,float r1,float y0,float y1){float t=clampf((p.y-y0)/(y1-y0),0,1);float d=(sqrtf(p.x*p.x+p.z*p.z)-mixf(r0,r1,t))*.97f,e=fmaxf(y0-p.y,p.y-y1);return fmaxf(d,e);}
static float bx(V p,V b){float x=fabsf(p.x)-b.x,y=fabsf(p.y)-b.y,z=fabsf(p.z)-b.z;return fminf(fmaxf(x,fmaxf(y,z)),0)+sqrtf(powf(fmaxf(x,0),2)+powf(fmaxf(y,0),2)+powf(fmaxf(z,0),2));}
static float dome(V p,float r,float hh,float y0,int rib){V q=v3(p.x,(p.y-y0)*r/hh,p.z);float R=r;if(rib){float a=atan2f(p.z,p.x);R+=.55f*powf(fabsf(cosf(a*rib*.5f)),24);}float d=(sqrtf(dot(q,q))-R)*.8f;return fmaxf(d,y0-p.y);}
/* Material: 1 Beton 2 Kugel 3 Antenne 4 Sandstein 5 Kupfer 6 Gold */
static float tower(V p,int*m){float d=cone(p,8.5f,4.6f,0,205),e;*m=1;e=cone(p,17,8.5f,0,9);if(e<d)d=e;
 V s=sub(p,v3(0,216,0));e=sqrtf(dot(s,s))-16.2f;if(e<d){d=e;*m=2;}e=cyl(p,5.6f,228,243);if(e<d){d=e;*m=1;}e=cyl(p,7.2f,236,238);if(e<d){d=e;*m=1;}
 e=cone(p,3.0f,2.2f,240,290);if(e<d){d=e;*m=3;}e=cone(p,1.7f,1.2f,288,335);if(e<d){d=e;*m=3;}e=cone(p,.95f,.5f,333,368);if(e<d){d=e;*m=3;}return d;}
static float dom(V p,int*m){float d,e;d=bx(sub(p,v3(0,14,0)),v3(50,14,30));*m=4;e=bx(sub(p,v3(0,29,0)),v3(51.5f,1.2f,31.5f));if(e<d)d=e;e=bx(sub(p,v3(0,17,-6)),v3(17,17,30));if(e<d)d=e;
 {float a=atan2f(p.z,p.x),r=20.5f+.5f*(cosf(a*24)>.2f);e=cyl(p,r,28,50);if(e<d)d=e;}e=cyl(p,22,49,51.5f);if(e<d)d=e;
 e=dome(p,20,25,51,16);if(e<d){d=e;*m=5;}e=cyl(p,4,74,84);if(e<d){d=e;*m=4;}e=dome(p,4.2f,6,84,8);if(e<d){d=e;*m=5;}e=cone(p,.7f,.35f,89,99);if(e<d){d=e;*m=6;}e=bx(sub(p,v3(0,95.5f,0)),v3(2,.45f,.4f));if(e<d){d=e;*m=6;}
 for(int i=0;i<4;i++){V q=sub(p,v3((i&1?40:-40),0,(i&2?22:-22)));e=cyl(q,7,28,43);if(e<d){d=e;*m=4;}e=cyl(q,7.7f,42,43.6f);if(e<d){d=e;*m=4;}e=dome(q,6.8f,9,43.5f,8);if(e<d){d=e;*m=5;}e=cyl(q,1.4f,51,56);if(e<d){d=e;*m=4;}e=cone(q,1.6f,.1f,56,60);if(e<d){d=e;*m=5;}}return d;}
static int cell(int i,int j,V*lo,V*hi,int k){float x=i*CS,z=j*CS;if(z<230)return 0;if(fabsf(x+CS/2-TX)<62&&fabsf(z+CS/2-TZ)<60)return 0;if(fabsf(x+CS/2-DX)<85&&fabsf(z+CS/2-DZ)<75)return 0;if(fabsf(x+CS/2-DX)<95&&z<DZ&&z>DZ-230)return 0;
 float st=rnd(i,j,1);if(st<.10f)return 0;float hh=15+9*rnd(i,j,2);if(rnd(i,j,3)>.95f&&z>1500)hh=38+58*rnd(i,j,4);if(z>2600&&rnd(i,j,3)>.93f)hh=45+80*rnd(i,j,4);
 if(z<900)hh=10+10*rnd(i,j,2);
 float a=3+5*rnd(i,j,5),b=3+6*rnd(i,j,6);if(k==0){*lo=v3(x+a*.4f,0,z+b*.4f);*hi=v3(x+CS-a*.4f,hh,z+CS-b*.4f);return 1;}
 float w=5+14*rnd(i,j,7),ox=x+7+(CS-14-w)*rnd(i,j,8),oz=z+8+10*rnd(i,j,9);*lo=v3(ox,hh,oz);*hi=v3(ox+w,hh+2+4.5f*rnd(i,j,10)*(1+(hh>40)*.8f),oz+10);return 1;}
typedef struct{float t;V n;int m;int i,j;V p;}Hit;
static int trace(V o,V d,float tmax,Hit*H0,int any){H0->t=tmax;H0->m=0;
 if(d.y<0){float t=-o.y/d.y;if(t<H0->t&&t>.01f){H0->t=t;H0->m=10;H0->n=v3(0,1,0);}}
 int i=floorf(o.x/CS),j=floorf(o.z/CS);int si=d.x>0?1:-1,sj=d.z>0?1:-1;float ix=1/(fabsf(d.x)<1e-7f?1e-7f*si:d.x),iz=1/(fabsf(d.z)<1e-7f?1e-7f*sj:d.z),iy=1/(fabsf(d.y)<1e-7f?1e-7f:d.y);
 float tx=((i+(si>0))*CS-o.x)*ix,tz=((j+(sj>0))*CS-o.z)*iz,t=0;
 for(int s=0;s<400&&t<H0->t;s++){float y=o.y+d.y*t,ye=o.y+d.y*fminf(tx,tz);if(fminf(y,ye)<135)for(int k=0;k<2;k++){V lo,hi;if(!cell(i,j,&lo,&hi,k))break;
   float a=(lo.x-o.x)*ix,b=(hi.x-o.x)*ix,x0=fminf(a,b),x1=fmaxf(a,b);a=(lo.y-o.y)*iy;b=(hi.y-o.y)*iy;float y0=fminf(a,b),y1=fmaxf(a,b);a=(lo.z-o.z)*iz;b=(hi.z-o.z)*iz;float z0=fminf(a,b),z1=fmaxf(a,b);
   float n=fmaxf(x0,fmaxf(y0,z0)),f=fminf(x1,fminf(y1,z1));if(n<f&&n>.02f&&n<H0->t){H0->t=n;H0->m=11+k;H0->i=i;H0->j=j;H0->n=n==x0?v3(-si,0,0):n==y0?v3(0,d.y>0?-1:1,0):v3(0,0,-sj);if(any)return 1;}}
  if(tx<tz){t=tx;tx+=CS*fabsf(ix);i+=si;}else{t=tz;tz+=CS*fabsf(iz);j+=sj;}if(o.y+d.y*t>140&&d.y>0)break;if(o.z+d.z*t>7000||(o.z+d.z*t<150&&d.z<0))break;}
 for(int b=0;b<2;b++){V c=b?v3(DX,0,DZ):v3(TX,0,TZ);float R=b?62:18,top=b?100:369;V q=sub(o,c);float A=d.x*d.x+d.z*d.z,B=q.x*d.x+q.z*d.z,C=q.x*q.x+q.z*q.z-R*R,D=B*B-A*C;if(D<0||A<1e-9f)continue;D=sqrtf(D);float t0=fmaxf(.05f,(-B-D)/A),t1=fminf((-B+D)/A,H0->t);
  int m;for(int s=0;s<180&&t0<t1;s++){V p=add(q,mul(d,t0));if(p.y>top&&d.y>0)break;float e=b?dom(p,&m):tower(p,&m);if(e<.03f){H0->t=t0;H0->m=m;H0->p=p;if(any)return 1;float h=.06f;int mm;
    #define F(P) (b?dom(P,&mm):tower(P,&mm))
    H0->n=norm(v3(F(add(p,v3(h,0,0)))-F(sub(p,v3(h,0,0))),F(add(p,v3(0,h,0)))-F(sub(p,v3(0,h,0))),F(add(p,v3(0,0,h)))-F(sub(p,v3(0,0,h)))));break;}t0+=fmaxf(e,.02f);}}
 return H0->m!=0;}
typedef struct{V sun,sc,amb,fog;float lit,flood,ex;}Ph;
int main(){V co=v3(14,62,0);float hor=.53f,k=.364f*2;int SS=3;
 Ph P[5]={{norm(v3(-.55f,.62f,-.56f)),v3(2.9f,2.7f,2.4f),v3(.42f,.55f,.80f),v3(.60f,.74f,.92f),0,0,.62f},
 {norm(v3(.90f,.17f,-.40f)),v3(4.0f,1.6f,.6f),v3(.22f,.19f,.33f),v3(.92f,.45f,.28f),.10f,.25f,.66f},
 {norm(v3(.6f,.2f,.7f)),v3(.28f,.13f,.12f),v3(.075f,.095f,.19f),v3(.42f,.24f,.25f),.34f,1.f,.95f},
 {norm(v3(.5f,.6f,-.6f)),v3(.045f,.06f,.10f),v3(.010f,.014f,.030f),v3(.030f,.034f,.062f),.24f,.9f,1.f},{norm(v3(-.88f,.20f,-.42f)),v3(3.1f,1.6f,1.1f),v3(.27f,.27f,.42f),v3(.88f,.60f,.54f),.06f,.12f,.66f}};
 V*c[5];for(int p=0;p<5;p++)c[p]=calloc(W*H,sizeof(V));float*al=calloc(W*H,4);
#pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)for(int s=0;s<SS*SS;s++){float u=((x+(s%SS+.5f)/SS)/W-.5f)*k,v=(hor-(y+(s/SS+.5f)/SS)/H)*k*H/W;V rd=norm(v3(u,v,1));Hit h;if(!trace(co,rd,9000,&h,0))continue;
  V p=add(co,mul(rd,h.t));V a=v3(.3f,.3f,.3f);float win=0;V wc=v3(1,.62f,.28f);float fl=0;int id=y*W+x;float gl=0;
  if(h.m==10){a=v3(.05f,.055f,.05f);float n=fbm(p.x*.06f,p.z*.06f,4,3);a=mul(a,1+n);if(rnd(floorf(p.x/9),floorf(p.z/9),50)>.93f){win=.6f;}}
  else if(h.m>=11){float r=rnd(h.i,h.j,20);V b0=v3(.42f,.38f,.33f),b1=v3(.30f,.25f,.22f),b2=v3(.38f,.40f,.42f);a=r<.45f?mixv(b0,b1,rnd(h.i,h.j,21)):mixv(b0,b2,rnd(h.i,h.j,22));
   if(h.n.y>.5f){float q=rnd(h.i,h.j,23);a=q<.35f?v3(.24f,.11f,.075f):v3(.15f,.155f,.165f);a=mul(a,.85f+.3f*rnd(floorf(p.x/2.2f),h.j,24));}
   else{float s0=fabsf(h.n.x)>.5f?p.z:p.x;float fx=s0/2.9f,fy=p.y/3.5f;int wi=floorf(fx),wj=floorf(fy);float gx=fx-wi,gy=fy-wj;if(gx>.24f&&gx<.76f&&gy>.26f&&gy<.80f&&h.m==11){a=v3(.045f,.055f,.07f);win=rnd(wi*7+h.i*131,wj+h.j*57,30);wc=rnd(wi,wj+h.i,31)<.8f?v3(1,.58f,.24f):v3(.8f,.85f,1);}else a=mul(a,.9f+.12f*(gy>.9f));if(h.m==12)a=v3(.2f,.2f,.21f);}}
  else if(h.m==1){a=v3(.50f,.49f,.47f);fl=.34f*expf(-h.p.y/120)+.10f;}
  else if(h.m==2){float y0=h.p.y-216,A=atan2f(h.p.z,h.p.x);a=v3(.55f,.57f,.60f);float f=(fmodf(A*12+100,1)<.12f||fmodf(y0*.55f+50,1)<.12f)?.75f:1;a=mul(a,f);if((y0>-3.8f&&y0<-1.4f)||(y0>.4f&&y0<2.6f)){a=v3(.05f,.06f,.07f);win=2;wc=v3(1,.72f,.42f);}fl=.20f;}
  else if(h.m==3){float yy=h.p.y;int b=(int)((yy-240)/11.5f);a=b&1?v3(.72f,.70f,.68f):v3(.55f,.06f,.045f);fl=.14f;}
  else if(h.m==4){a=v3(.40f,.36f,.30f);float s0=fabsf(h.n.x)>.7f?h.p.z:h.p.x;if(h.p.y<28&&fabsf(h.n.y)<.5f){float q=fmodf(s0+300,7.f);if(q>2.2f&&q<4.8f&&h.p.y>6&&h.p.y<22){a=v3(.08f,.08f,.085f);win=.5f+.5f*rnd(floorf((s0+300)/7),0,41);}}fl=.62f*(.35f+.65f*expf(-fmodf(h.p.y,28.5f)/13));}
  else if(h.m==5){a=v3(.17f,.33f,.28f);float A=atan2f(h.p.z,h.p.x);a=mul(a,.85f+.2f*(fmodf(A*20+100,1)>.5f));fl=.30f;}
  else {a=v3(.8f,.55f,.18f);fl=.5f;}
  float ao=h.m==11&&h.n.y<.5f?.45f+.55f*clampf(p.y/18,0,1):h.m==10?.4f:1;
  for(int q=0;q<5;q++){Ph*Z=P+q;Hit g;V o=add(p,mul(h.n,.25f));float nl=fmaxf(0,dot(h.n,Z->sun));float sh=0;if(nl>0&&q!=2)sh=!trace(o,Z->sun,2500,&g,1);if(q==2)sh=.5f;
   V li=add(mul(Z->sc,nl*sh),mul(Z->amb,ao*(.6f+.4f*h.n.y)));li=add(li,mul(v3(1.0f,.66f,.36f),fl*Z->flood*(h.m==1||h.m==2||h.m==3?.65f:1.f)));V col=mulv(a,li);
   if(h.m==2){V r=sub(rd,mul(h.n,2*dot(rd,h.n)));float sp=powf(fmaxf(0,dot(r,Z->sun)),60);col=add(col,mul(Z->sc,sp*1.5f*sh));col=add(col,mul(Z->fog,.18f));}
   if(win>0){if(h.m==2)col=add(col,mul(wc,((q==2||q==3)?.85f:q==1?.35f:0)));else if(win<Z->lit*(h.m==4?2.6f:h.m==10?0:1.f))col=add(col,mul(wc,(.45f+.8f*fmodf(win*97,1))*((q==1||q==4)?.5f:.8f)));else if((q<2||q==4)&&nl*sh>.1f)col=add(col,mul(Z->sc,.02f));if(h.m==10&&(q==2||q==3))col=add(col,mul(v3(1,.55f,.2f),.5f));}
   float fo=1-expf(-powf(h.t/(q==0?4600.f:4600.f),1.15f));fo*=expf(-fmaxf(0,p.y-30)*.0016f);col=mixv(col,mul(Z->fog,q==0?.9f:.66f),fo);
   c[q][id]=add(c[q][id],mul(col,Z->ex/(SS*SS)));}
  al[id]+=1.f/(SS*SS);}
 /* weiches Leuchten um helle Lichter */
 for(int q=1;q<5;q++){int w4=W/4,h4=H/4;V*g=calloc(w4*h4,sizeof(V)),*t=calloc(w4*h4,sizeof(V));for(int y=0;y<H;y++)for(int x=0;x<W;x++){V a=c[q][y*W+x];float m=fmaxf(a.x,fmaxf(a.y,a.z));float f=fmaxf(0,m-.30f)/(m+1e-4f);g[(y/4)*w4+x/4]=add(g[(y/4)*w4+x/4],mul(a,f/16));}
  for(int pass=0;pass<2;pass++){for(int y=0;y<h4;y++)for(int x=0;x<w4;x++){V s=v3(0,0,0);for(int i=-6;i<=6;i++){int a=pass?x:x+i,b=pass?y+i:y;if(a<0||b<0||a>=w4||b>=h4)continue;s=add(s,mul(g[b*w4+a],expf(-i*i/9.f)/5.3f));}t[y*w4+x]=s;}V*z=g;g=t;t=z;}
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float fx=clampf((x-1.5f)/4,0,w4-1.01f),fy=clampf((y-1.5f)/4,0,h4-1.01f);int i=fx,j=fy;V a=mixv(mixv(g[j*w4+i],g[j*w4+i+1],fx-i),mixv(g[(j+1)*w4+i],g[(j+1)*w4+i+1],fx-i),fy-j);c[q][y*W+x]=add(c[q][y*W+x],mul(a,.8f*al[y*W+x]));}}
 for(int p=0;p<5;p++){char f[64];sprintf(f,"berlin_%s.raw",PH[p]);out(f,c[p],al);}
}
