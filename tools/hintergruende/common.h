#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <omp.h>
typedef struct{float x,y,z;}V;
static inline V v3(float x,float y,float z){V a={x,y,z};return a;}
static inline V add(V a,V b){return v3(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline V sub(V a,V b){return v3(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V mul(V a,float s){return v3(a.x*s,a.y*s,a.z*s);}
static inline V mulv(V a,V b){return v3(a.x*b.x,a.y*b.y,a.z*b.z);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V norm(V a){return mul(a,1.f/sqrtf(dot(a,a)+1e-20f));}
static inline V mixv(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
static inline float clampf(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float sst(float a,float b,float x){x=clampf((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static inline float mixf(float a,float b,float t){return a+(b-a)*t;}
static inline uint32_t hsh(int x,int y,int s){uint32_t h=x*374761393u+y*668265263u+s*2246822519u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
static inline float rnd(int x,int y,int s){return (hsh(x,y,s)&0xffffff)/16777215.f;}
static inline float vn(float x,float y,int s){int i=floorf(x),j=floorf(y);float f=x-i,g=y-j;f=f*f*f*(f*(f*6-15)+10);g=g*g*g*(g*(g*6-15)+10);
 return mixf(mixf(rnd(i,j,s),rnd(i+1,j,s),f),mixf(rnd(i,j+1,s),rnd(i+1,j+1,s),f),g)*2-1;}
static inline float fbm(float x,float y,int o,int s){float a=.5f,r=0;for(int i=0;i<o;i++){r+=a*vn(x,y,s+i);float t=.8f*x*2+.6f*y*2;y=-.6f*x*2+.8f*y*2;x=t;a*=.5f;}return r;}
static inline float ridged(float x,float y,int o,int s){float a=.5f,r=0,w=1;for(int i=0;i<o;i++){float n=1-fabsf(vn(x,y,s+i));n*=n;n*=w;w=clampf(n*1.8f,0,1);r+=a*n;float t=.8f*x*2+.6f*y*2;y=-.6f*x*2+.8f*y*2;x=t;a*=.5f;}return r;}
static inline float aces(float x){x*=.8f;return clampf((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f),0,1);}
static inline uint8_t enc(float x,float d){x=aces(x);x=x<=.0031308f?12.92f*x:1.055f*powf(x,1/2.4f)-.055f;return (uint8_t)clampf(x*255+d,0,255);}
#define W 1920
#define H 1080
static void out(const char*fn,V*c,float*al){uint8_t*b=malloc(W*H*4);for(int i=0;i<W*H;i++){float a=al?al[i]:1;V k=a>1e-3?mul(c[i],1/a):v3(0,0,0);float d=rnd(i%W,i/W,77);
 b[i*4]=enc(k.x,d);b[i*4+1]=enc(k.y,d);b[i*4+2]=enc(k.z,d);b[i*4+3]=(uint8_t)(clampf(a,0,1)*255+.5f);}FILE*f=fopen(fn,"wb");fwrite(b,1,W*H*4,f);fclose(f);free(b);}
static const char*PH[5]={"day","gold","dusk","night","dawn"};
