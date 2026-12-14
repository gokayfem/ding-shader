#include "play.h"
// Instances are batched by parametric grid. The shore is always the last batch
// and is excluded from the mirror and directional shadow passes.
static constexpr int grids[][2]={
 {4,3},{6,4},{8,6},{12,6},{14,10},{20,12},{28,16},{40,22},{56,30},
 {80,42},{96,48},{56,10},{96,10},{192,8},{192,96},{288,168},{400,256}};
static constexpr int N=sizeof(grids)/sizeof(grids[0]);
struct Batch {int width,height,offset,count;};
static Batch calls[N];
static Part gpu[10240];
static int category[10240];
static_assert(sizeof(Part)==160 && sizeof(Frame)==400);
int selectGrid(const Part& m,int quality){
 const int shape=m.info.x;
 if(shape==6)return N-3+quality;
 const V center=m.O.xyz;
 const V view=center-f.eye.xyz;
 const float depth=dot(view,f.fw.xyz);
 float radius=max({length(m.X.xyz),length(m.Y.xyz),length(m.Z.xyz)});
 switch(shape){
 case 1:radius*=max({length(m.a.xyz),length(m.b.xyz),length(m.c.xyz),length(m.d.xyz)})+.31f;break;
 case 2:radius*=m.a.x+m.a.y;break;
 case 3:case 11:radius*=1.42;break;
 case 4:case 7:radius*=1.12;break;
 case 5:case 8:case 14:radius*=2.14;break;
 case 9:radius*=11.;break;
 default:radius*=1.28;
 }
 float lateral=fabsf(dot(view,f.rt.xyz));
 if(depth+radius<0||lateral>f.rt.w*depth+radius*1.8f+.89f)return -1;
 float extent=radius/max(.016f,depth*f.rt.w);
 if(extent<.00073 && m.info.y!=11)return -1;
 if(m.info.y==11||m.info.y==12)return extent<.004?0:1;
 const float factor=quality==2?1.f:quality==1?.83f:.624f;
 if(shape==11)return quality==0?12:13;
 if(shape==2)return m.info.z>=96?12:11;
 if(shape==12||shape==13)return 11;
 if(shape==5)return quality==0?8:10;
 if(shape==9)return quality==0?8:10;
 if(shape==3)return quality==0?9:10;
 if(shape==4)return extent>.06f?11:5;
 float target=min(m.info.z*factor,6.f+extent*172.f*factor);
 for(int i=1;i<=10;i++)if(target<=grids[i][0])return i;
 return 10;
}
extern "C" {
Frame* frame(){return &f;}
Part* data_ptr(){return gpu;}
Batch* batches(){return calls;}
int scene(int index,int quality,int sample,int samples,int cover){
 float anchor=index/24.f;
 // Do not let the shutter straddle an editorial cut.
 float time=anchor+((sample+.5f)/samples-.5f)*.419f/24.f;
 if(time<0||shotNo(anchor)!=shotNo(time))time=anchor;
 for(int cut:inserts)if(cut==index && time<anchor)time=anchor;
 world(time,cover!=0);
 if(samples>1) {
  float x=(sample+.5f)/samples-.5f;
  float y=((sample*(samples-1)%samples)+.5f)/samples-.5f;
  if(samples==4){x=(float((sample*3+1)%4)-1.5f)*.25f;y=(float((sample*2+sample/2)%4)-1.5f)*.25f;}
  f.sx.w=x*2;f.sy.w=y*2;
 }
 if(parts.size()>10240)__builtin_trap();
 for(int i=0;i<N;i++)calls[i]={grids[i][0],grids[i][1],0,0};
 for(size_t i=0;i<parts.size();i++){
  int g=category[i]=selectGrid(parts[i],quality);
  if(g>=0)calls[g].count++;
 }
 int at=0;
 for(auto& b:calls){b.offset=at;at+=b.count;b.count=0;}
 for(size_t i=0;i<parts.size();i++)if(category[i]>=0){
  Batch& b=calls[category[i]];
  gpu[b.offset+b.count++]=parts[i];
 }
 return N;
}
}
