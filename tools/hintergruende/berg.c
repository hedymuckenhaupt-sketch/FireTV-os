#include "common.h"
#define N 2048
#define SX 16.f
static float h[N*N];
static inline float gx(float x){return (x+8)/SX*N;} static inline float gz(float z){return z/SX*N;}
static float samp(float x,float z){float u=clampf(gx(x),1,N-3),v=clampf(gz(z),1,N-3);int i=u,j=v;float f=u-i,g=v-j;f=f*f*(3-2*f)*.5f+f*.5f;g=g*g*(3-2*g)*.5f+g*.5f;float*p=h+j*N+i;return mixf(mixf(p[0],p[1],f),mixf(p[N],p[N+1],f),g);}
static float peak(float x,float z,float px,float pz,float Hh,float R,float ph,int k){float dx=x-px,dz=z-pz,r=sqrtf(dx*dx+dz*dz),t=atan2f(dz,dx);float ar=1+.30f*cosf(k*t+ph)+.12f*cosf((k+2)*t+ph*2);float q=1-r/(R*ar);return q>0?Hh*powf(q,1.28f):0;}
static void erode(int drops){int R=3;float bw[49];int bo[49],nb=0;float sw=0;for(int y=-R;y<=R;y++)for(int x=-R;x<=R;x++){float d=sqrtf(x*x+y*y);if(d<R){bw[nb]=R-d;bo[nb]=y*N+x;sw+=bw[nb++];}}for(int i=0;i<nb;i++)bw[i]/=sw;
 float sc=N/SX; for(int i=0;i<N*N;i++)h[i]*=sc; unsigned s=12345;
 for(int d=0;d<drops;d++){float px=8+rand_r(&s)/(float)RAND_MAX*(N-17),py=8+rand_r(&s)/(float)RAND_MAX*(N-17),dx=0,dy=0,sp=1,wa=1,se=0;
  for(int l=0;l<60;l++){int i=px,j=py;float f=px-i,g=py-j;float*p=h+j*N+i;float a=p[0],b=p[1],c=p[N],e=p[N+1];float gxx=(b-a)*(1-g)+(e-c)*g,gyy=(c-a)*(1-f)+(e-b)*f,hh=mixf(mixf(a,b,f),mixf(c,e,f),g);
   dx=dx*.08f-gxx*.92f;dy=dy*.08f-gyy*.92f;float L=sqrtf(dx*dx+dy*dy);if(L<1e-6f)break;dx/=L;dy/=L;float nx=px+dx,ny=py+dy;if(nx<6||ny<6||nx>N-8||ny>N-8)break;
   int ii=nx,jj=ny;float ff=nx-ii,gg=ny-jj;float*q=h+jj*N+ii;float nh=mixf(mixf(q[0],q[1],ff),mixf(q[N],q[N+1],ff),gg),dh=nh-hh;
   float cap=fmaxf(-dh*sp*wa*3.f,.01f);
   if(se>cap||dh>0){float am=dh>0?fminf(dh,se):(se-cap)*.3f;se-=am;p[0]+=am*(1-f)*(1-g);p[1]+=am*f*(1-g);p[N]+=am*(1-f)*g;p[N+1]+=am*f*g;}
   else{float am=fminf((cap-se)*.3f,-dh);for(int k=0;k<nb;k++)p[bo[k]]-=am*bw[k];se+=am;}
   sp=sqrtf(fmaxf(0,sp*sp-dh*4));if(sp>6)sp=6;wa*=.985f;px=nx;py=ny;}}
 for(int i=0;i<N*N;i++)h[i]/=sc;}
typedef struct{V sun,sc,amb,fog,back;float expo;}Ph;
int main(){
#pragma omp parallel for schedule(dynamic,16)
 for(int j=0;j<N;j++)for(int i=0;i<N;i++){float x=i/(float)N*SX-8,z=j/(float)N*SX;
  float wx=x+.38f*fbm(x*.7f,z*.7f,4,10),wz=z+.38f*fbm(x*.7f+9,z*.7f+4,4,20);
  float a=peak(wx,wz,2.75f,8.f,2.75f,3.1f,.6f,3);
  a=fmaxf(a,peak(wx,wz,5.6f,10.2f,1.95f,2.9f,2.f,3));a=fmaxf(a,peak(wx,wz,-1.0f,11.4f,1.62f,2.9f,1.2f,4));a=fmaxf(a,peak(wx,wz,-4.4f,12.4f,1.75f,3.2f,.2f,3));a=fmaxf(a,peak(wx,wz,-6.9f,10.6f,1.35f,2.7f,1.8f,4));a=fmaxf(a,peak(wx,wz,.5f,9.3f,1.15f,1.9f,2.5f,3));
  a=fmaxf(a,peak(wx,wz,-3.f,8.6f,.72f,2.2f,.9f,3));
  float m=sst(3.0f,7.f,z);
  float r=ridged(x*.55f+3,z*.55f,7,40);
  float g=a+(.10f+.30f*clampf(a,0,1.4f))*r*m*1.15f+.05f*fbm(x*2.5f,z*2.5f,6,60);
  float fgd=.20f*(fbm(x*.5f+2,z*.5f,5,80)+.55f)*(1-sst(3.5f,6.5f,z));
  h[j*N+i]=g+fgd;}
 erode(900000);
 V co=v3(0,.52f,0);float hor=.665f,k=.577f*2;
 int SS=2;Ph P[5]={
  {norm(v3(-.62f,.62f,-.55f)),v3(3.3f,3.05f,2.7f),v3(.42f,.58f,.92f),v3(.62f,.78f,1.0f),v3(.1f,.1f,.1f),.62f},
  {norm(v3(.93f,.20f,-.42f)),v3(4.6f,1.75f,.62f),v3(.20f,.17f,.30f),v3(.95f,.42f,.28f),v3(.1f,.05f,.05f),.68f},
  {norm(v3(.85f,.10f,-.35f)),v3(.62f,.22f,.20f),v3(.095f,.14f,.31f),v3(.21f,.17f,.33f),v3(0,0,0),.95f},
  {norm(v3(.55f,.62f,-.55f)),v3(.17f,.22f,.36f),v3(.012f,.018f,.042f),v3(.022f,.034f,.075f),v3(0,0,0),1.05f},{norm(v3(-.90f,.22f,-.42f)),v3(3.6f,1.75f,1.15f),v3(.26f,.27f,.44f),v3(.90f,.58f,.52f),v3(0,0,0),.66f}};
 V*c[5];for(int p=0;p<5;p++)c[p]=calloc(W*H,sizeof(V));float*al=calloc(W*H,4);
#pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)for(int s=0;s<SS*SS;s++){
  float u=((x+(s%SS+.5f)/SS)/W-.5f)*k,v=(hor-(y+(s/SS+.5f)/SS)/H)*k*H/W;V rd=norm(v3(u,v,1));float t=.25f,pt=t;int hit=0;
  while(t<17){V p=add(co,mul(rd,t));if(p.y>3.3f&&rd.y>0)break;if(p.z>15.9f)break;float d=p.y-samp(p.x,p.z);if(d<.0004f*t){hit=1;break;}pt=t;t+=fmaxf(.0012f*t,d*.33f);}
  if(!hit)continue;float lo=pt,hi=t;for(int i=0;i<7;i++){float m=(lo+hi)/2;V p=add(co,mul(rd,m));if(p.y<samp(p.x,p.z))hi=m;else lo=m;}t=hi;
  V p=add(co,mul(rd,t));float e=fmaxf(.008f,.0011f*t);
  float hx=samp(p.x+e,p.z)-samp(p.x-e,p.z),hz=samp(p.x,p.z+e)-samp(p.x,p.z-e);
  float e2=.004f,q=26;float n0=ridged(p.x*q,p.z*q,3,90);float dnx=(ridged((p.x+e2)*q,p.z*q,3,90)-n0),dnz=(ridged(p.x*q,(p.z+e2)*q,3,90)-n0);
  V ns=norm(v3(-hx/(2*e),1,-hz/(2*e)));float am=.55f;V nr=norm(v3(-hx/(2*e)*1.15f-dnx*am*2.2f,1,-hz/(2*e)*1.15f-dnz*am*2.2f));
  float sn=fbm(p.x*5,p.z*5,5,120)*.5f+.25f*fbm(p.x*40,p.z*40,3,130);
  float snow=sst(.50f,.62f,ns.y+sn*.28f+(p.y-1.2f)*.10f)*sst(.62f,1.02f,p.y+sn*.7f);
  float st=.5f+.5f*sinf(p.y*95+7*fbm(p.x*3,p.z*3,4,140));V rock=mixv(v3(.105f,.098f,.098f),v3(.20f,.175f,.16f),st*.5f+.5f*(n0));
  float veg=sst(.75f,.45f,p.y+sn*.5f)*sst(.5f,.75f,ns.y);rock=mixv(rock,v3(.030f,.040f,.022f),veg);
  V alb=mixv(rock,v3(.86f,.88f,.92f),snow);V n=norm(mixv(nr,ns,snow*.72f));
  float ao=1;{float r2=.10f;for(int a=0;a<6;a++){float A=a*1.047f;float d=samp(p.x+cosf(A)*r2,p.z+sinf(A)*r2)-p.y;ao-=clampf(d/r2,0,1.5f)*.10f;}ao=clampf(ao,.25f,1);}
  for(int q2=0;q2<5;q2++){Ph*P0=P+q2;float sh=1,tt=.02f;V o=add(p,v3(0,.004f,0));for(int i=0;i<110&&tt<6;i++){V w=add(o,mul(P0->sun,tt));if(w.y>3.2f)break;float d=w.y-samp(w.x,w.z);sh=fminf(sh,.5f+18*d/tt);if(sh<0)break;tt+=clampf(d*.5f,.012f,.15f);}sh=clampf(sh,0,1);sh=sh*sh*(3-2*sh);
   float nl=fmaxf(0,dot(n,P0->sun));float up=.5f+.5f*n.y;V li=add(mul(P0->sc,nl*sh),mul(P0->amb,ao*(.35f+.65f*up)));li=add(li,mul(P0->sc,.05f*snow*fmaxf(0,.5f-.5f*n.y+.2f)));
   V col=mulv(alb,li);float fo=1-expf(-powf(t/ (q2==0?30.f:24.f),1.25f)*1.3f);float hf=(1-expf(-t*.16f))*expf(-fmaxf(0,p.y-.12f)*3.4f)*(q2==3?.55f:.62f);fo=clampf(fo+hf*(1-fo),0,1);
   V fc=P0->fog;fc=mul(fc,q2==0?.85f:(q2==1||q2==4)?.42f:.55f);col=mixv(col,fc,fo);col=mul(col,P0->expo);
   int id=y*W+x;c[q2][id]=add(c[q2][id],mul(col,1.f/(SS*SS)));}
  al[y*W+x]+=1.f/(SS*SS);}
 for(int p=0;p<5;p++){char f[64];sprintf(f,"berg_%s.raw",PH[p]);out(f,c[p],al);}
}
