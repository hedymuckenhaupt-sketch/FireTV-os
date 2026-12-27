#include "common.h"
/* Blatt: Mittelrippe als Bezier, Koordinaten in Bildhöhen */
static float BX[4]={1.02f,1.22f,1.52f,1.98f},BY[4]={.515f,.46f,.22f,-.03f};
static float BX2[4]={1.62f,1.60f,1.66f,1.95f},BY2[4]={1.02f,.70f,.45f,.27f};
#define SG 600
static float cx[2][SG+1],cy[2][SG+1],tx[2][SG+1],ty[2][SG+1];
static void prep(int b,float*X,float*Y){for(int i=0;i<=SG;i++){float t=i/(float)SG,s=1-t;cx[b][i]=s*s*s*X[0]+3*s*s*t*X[1]+3*s*t*t*X[2]+t*t*t*X[3];cy[b][i]=s*s*s*Y[0]+3*s*s*t*Y[1]+3*s*t*t*Y[2]+t*t*t*Y[3];
 float dx=3*s*s*(X[1]-X[0])+6*s*t*(X[2]-X[1])+3*t*t*(X[3]-X[2]),dy=3*s*s*(Y[1]-Y[0])+6*s*t*(Y[2]-Y[1])+3*t*t*(Y[3]-Y[2]),l=sqrtf(dx*dx+dy*dy);tx[b][i]=dx/l;ty[b][i]=dy/l;}}
static int uv(int b,float x,float y,float*u,float*v){float bd=1e9;int bi=0;for(int i=0;i<=SG;i+=8){float dx=x-cx[b][i],dy=y-cy[b][i],d=dx*dx+dy*dy;if(d<bd){bd=d;bi=i;}}int a=bi-8<0?0:bi-8,z=bi+8>SG?SG:bi+8;bd=1e9;for(int i=a;i<=z;i++){float dx=x-cx[b][i],dy=y-cy[b][i],d=dx*dx+dy*dy;if(d<bd){bd=d;bi=i;}}
 float dx=x-cx[b][bi],dy=y-cy[b][bi];float al=dx*tx[b][bi]+dy*ty[b][bi];*u=bi/(float)SG+al*.8f*(bi==0||bi==SG)+al*.9f*(bi>0&&bi<SG);*v=dx*-ty[b][bi]+dy*tx[b][bi];return bi>0||al>-.001f;}
static float wid(float u,float v){u=clampf(u,0,1);float w=.212f*powf(sinf(3.14159f*powf(clampf(u*.93f,0,1),.92f)),1.12f)*(.80f+.20f*sst(0,.35f,u));return w*(v<0?.98f:.62f);}
/* Höhe + Abstand zur nächsten Seitenader */
static float hgt(float u,float v,float*vein,float*fine){float w=wid(u,v)+1e-4f,q=fabsf(v)/w;float ph=u*15.f-powf(q,1.25f)*2.1f*(w/.2f)+(v<0?.45f:0);float f=ph-floorf(ph);float d=fminf(f,1-f);*vein=expf(-d*d*900/(1+q*2.f))*(1-q*.55f);float mid=expf(-v*v/(.0042f*.0042f)*(.35f+u));
 float g=ph*9;float ff=g-floorf(g);*fine=expf(-(ff-.5f)*(ff-.5f)*40);float cr=v*430+40*vn(u*60,v*60,5);float c2=cr*.05f-floorf(cr*.05f);*fine=fmaxf(*fine,.7f*expf(-(c2-.5f)*(c2-.5f)*60));
 float h=(v<0?.30f:-.42f)*fabsf(v)*(1-.35f*q)-.055f*q*q*q*q*(v<0?1:.4f);h+=.0052f*sinf(3.14159f*f)*(1-.4f*q);h-=.0016f* *vein;h-=.006f*mid;h-=.00022f* *fine;h+=.010f*fbm(u*4,v*9,3,8);*vein=fmaxf(*vein,mid);return h;}
typedef struct{float x,y,r;}Dr;static Dr D[900];static int nd=0;
typedef struct{V sun,sc,amb,trans;float ex;V top,bot;V b0,b1;float hl;}Ph;
int main(){prep(0,BX,BY);prep(1,BX2,BY2);
 D[nd++]=(Dr){1.365f,.300f,.041f};D[nd++]=(Dr){1.462f,.178f,.020f};D[nd++]=(Dr){1.285f,.375f,.014f};D[nd++]=(Dr){1.60f,.16f,.017f};D[nd++]=(Dr){1.52f,.262f,.012f};
 for(int k=0;k<40000&&nd<430;k++){float u=.05f+.92f*rnd(k,1,3),v=(rnd(k,2,3)*2-1);v*=wid(u,v)*.92f;int i=clampf(u*SG,0,SG);float x=cx[0][i]-ty[0][i]*v,y=cy[0][i]+tx[0][i]*v;float q=rnd(k,3,3);float r=.0018f+.0125f*powf(q,5.5f);if(vn(x*7,y*7,31)<-.05f)continue;if(fabsf(v)<r)continue;int ok=1;for(int j=0;j<nd;j++){float dx=D[j].x-x,dy=D[j].y-y;if(dx*dx+dy*dy<powf(D[j].r+r*1.15f,2)){ok=0;break;}}if(ok)D[nd++]=(Dr){x,y,r};}
 Ph P[5]={{norm(v3(-.35f,-.62f,.70f)),v3(2.5f,2.4f,1.9f),v3(.42f,.52f,.46f),v3(.34f,.62f,.05f),.80f,v3(.10f,.20f,.05f),v3(.015f,.045f,.012f),v3(.55f,.80f,.22f),v3(.85f,.95f,.55f),1.f},
 {norm(v3(.72f,-.30f,.42f)),v3(3.0f,1.45f,.50f),v3(.22f,.20f,.17f),v3(.95f,.55f,.05f),.72f,v3(.22f,.12f,.03f),v3(.030f,.026f,.010f),v3(1.1f,.55f,.12f),v3(1.3f,.80f,.30f),1.f},
 {norm(v3(-.3f,-.7f,.6f)),v3(.26f,.32f,.46f),v3(.10f,.16f,.24f),v3(.05f,.13f,.06f),1.0f,v3(.035f,.065f,.095f),v3(.008f,.018f,.022f),v3(.12f,.25f,.30f),v3(.40f,.30f,.35f),.8f},
 {norm(v3(.55f,-.6f,.55f)),v3(.20f,.28f,.42f),v3(.012f,.022f,.036f),v3(.012f,.035f,.02f),1.0f,v3(.008f,.016f,.028f),v3(.002f,.005f,.007f),v3(.05f,.10f,.13f),v3(.12f,.17f,.22f),.9f},{norm(v3(-.70f,-.30f,.45f)),v3(2.6f,1.7f,1.15f),v3(.30f,.34f,.38f),v3(.50f,.62f,.10f),.74f,v3(.14f,.17f,.12f),v3(.022f,.038f,.026f),v3(.80f,.62f,.42f),v3(1.0f,.85f,.70f),1.f}};
 float rat=W/(float)H;
 /* Hintergrund, halb so groß, weich */
 {int w=W,h=H;for(int p=0;p<5;p++){V*c=calloc(w*h,sizeof(V));
#pragma omp parallel for
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){float X=x/(float)H,Y=y/(float)H;float g=sst(1.05f,-.1f,Y)*(.35f+.65f*sst(.1f,1.5f,X));V k=mixv(P[p].bot,P[p].top,g);k=mul(k,.75f+.55f*fbm(X*2.1f+3,Y*2.1f,3,p==0?60:60));
   for(int i=0;i<34;i++){float bx=rnd(i,1,9)*rat,by=powf(rnd(i,2,9),1.3f)*1.0f,r=.045f+.10f*rnd(i,3,9);float d=sqrtf((X-bx)*(X-bx)+(Y-by)*(Y-by))/r;float e=.35f+.4f*rnd(i,7,9);float m=1-sst(1-e,1+e*.4f,d);float s=.028f+.055f*rnd(i,4,9);s*=.35f+.9f*sst(.2f,1.6f,bx);k=add(k,mul(mixv(P[p].b0,P[p].b1,rnd(i,5,9)),m*s));}
   /* unscharfes zweites Blatt */
   {float acc=0,vv=0,sh=0;for(int s=0;s<24;s++){float a=s*2.4f,r=.034f*sqrtf((s+.5f)/24);float u,v;if(uv(1,X+cosf(a)*r,Y+sinf(a)*r,&u,&v)){float wd=.13f*powf(sinf(3.1416f*clampf(powf(clampf(u,0,1),.75f)*.96f,0,1)),.8f);if(fabsf(v)<wd){acc+=1;vv+=expf(-v*v*9000);sh+=v<0?1:.55f;}}}acc/=24;if(acc>0){sh/=24*acc;V lf=mul(mixv(mul(P[p].trans,.33f),mul(P[p].amb,.18f),.35f),sh);lf=add(lf,mul(P[p].b0,.05f*vv/24));k=mixv(k,lf,acc*.92f);}}
   c[y*w+x]=mul(k,1);}
  char f[64];sprintf(f,"blattbg_%s.raw",PH[p]);out(f,c,0);free(c);}}
 int SS=2;V*c[5];for(int p=0;p<5;p++)c[p]=calloc(W*H,sizeof(V));float*al=calloc(W*H,4);
#pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)for(int s=0;s<SS*SS;s++){float X=(x+(s%SS+.5f)/SS)/H,Y=(y+(s/SS+.5f)/SS)/H;if(X<.95f)continue;
  float u,v;if(!uv(0,X,Y,&u,&v))continue;float w=wid(u,v)*(1+.012f*vn(u*46,v>0,14));if(fabsf(v)>w)continue;
  Dr*dr=0;float sd=1;for(int i=0;i<nd;i++){float dx=X-D[i].x,dy=(Y-D[i].y)*1.12f,d=sqrtf(dx*dx+dy*dy)/D[i].r;if(d<1){dr=D+i;break;}if(d<1.7f){sd=fminf(sd,.45f+.55f*sst(1.0f,1.6f,d));}}
  float sx=X,sy=Y,dd=0,ddx=0,ddy=0;if(dr){ddx=(X-dr->x)/dr->r;ddy=(Y-dr->y)*1.12f/dr->r;dd=sqrtf(ddx*ddx+ddy*ddy);float mag=1-.42f*(1-dd*dd);sx=dr->x+(X-dr->x)*mag-ddx*dr->r*.55f*dd*dd*dd;sy=dr->y+(Y-dr->y)*mag-ddy*dr->r*.55f*dd*dd*dd;}
  float e=.0007f,vn0,fn,a,b;uv(0,sx,sy,&u,&v);float h0=hgt(u,v,&vn0,&fn);float u1,v1;uv(0,sx+e,sy,&u1,&v1);float hx=hgt(u1,v1,&a,&b)-h0;uv(0,sx,sy+e,&u1,&v1);float hy=hgt(u1,v1,&a,&b)-h0;hx=clampf(hx/e,-1.4f,1.4f);hy=clampf(hy/e,-1.4f,1.4f);
  V n=norm(v3(-hx,-hy,1));float q=fabsf(v)/(wid(u,v)+1e-4f);V base=mixv(v3(.055f,.20f,.018f),v3(.10f,.30f,.030f),.5f+.5f*fbm(u*9,v*22,4,70));base=mixv(base,v3(.30f,.46f,.12f),clampf(vn0*.75f+fn*.10f,0,.9f));base=mixv(base,v3(.24f,.33f,.06f),sst(.93f,1.f,q)*.6f);if(v>0)base=mul(base,.62f);
  for(int p=0;p<5;p++){Ph*Z=P+p;float nl=fmaxf(0,dot(n,Z->sun));V li=add(mul(Z->sc,nl),mul(Z->amb,.7f+.3f*n.z));V col=mulv(base,li);col=add(col,mul(Z->trans,(.10f+.16f*vn0+.03f*fn)*(v<0?1:.5f)*(1-.3f*q)));
   V hv=norm(add(Z->sun,v3(0,0,1)));float nh=fmaxf(0,dot(n,hv));col=add(col,mul(Z->sc,.075f*powf(nh,28)+.03f*powf(nh,7)));
   if(!dr)col=mul(col,sd);
   else{float nz=sqrtf(fmaxf(0,1-dd*dd));V dn=v3(ddx,ddy,nz*.85f+.08f);dn=norm(dn);float op=-(ddx*Z->sun.x+ddy*Z->sun.y);col=mul(col,.62f+.75f*sst(-.4f,1.f,op)*(.4f+dd));col=add(col,mul(mulv(Z->sc,v3(.25f,.42f,.14f)),.55f*powf(clampf(op,0,1),2.2f)*sst(1.f,.75f,dd)));
     float rim=sst(.80f,1.f,dd);col=mul(col,1-.55f*rim*(op<0?1:.35f));float fr=.03f+.6f*powf(1-nz,4);col=add(col,mul(add(Z->amb,mul(Z->sc,.12f)),fr*.7f*fmaxf(.2f,-ddy+.3f)));
     float sp=dot(dn,hv);col=add(col,mul(Z->sc,Z->hl*(5.f*sst(.985f,.997f,sp)+.25f*powf(fmaxf(0,sp),60))));}
   c[p][y*W+x]=add(c[p][y*W+x],mul(col,Z->ex/(SS*SS)));}
  al[y*W+x]+=1.f/(SS*SS);}
 for(int p=0;p<5;p++){char f[64];sprintf(f,"blatt_%s.raw",PH[p]);out(f,c[p],al);}
}
