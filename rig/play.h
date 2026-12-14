#include "geometry.h"
#include <vector>
#include <algorithm>
#include <cmath>
using simd::float3;using simd::float4;using simd::length;using simd::dot;using simd::cross;using simd::normalize;
#include "common.h"
using V=float3;
using Q=float4;
using namespace std;
constexpr float PI=3.14159265f,tau=PI*2;
V v(float x=0,float y=0,float z=0){return V{x,y,z};}
Q q(float x=0,float y=0,float z=0,float w=0){return Q{x,y,z,w};}
Q Qv(V x,float w=0){return q(x.x,x.y,x.z,w);}
V X=v(1),Y=v(0,1),Z=v(0,0,1);
float sat(float x){return fmax(0,fmin(1,x));}
float S(float a,float b,float t){float f=sat((t-a)/(b-a));return f*f*(3-2*f);}
float W(float a,float b,float c,float d,float t){return S(a,b,t)*S(d,c,t);}
float g(float a,float b,float t){float z=(a-t)/b;return expf(-z*z);}
float keys(float t,initializer_list<float> k){auto i=k.begin();float a=*i++,b=*i++;while(i<k.end()){float c=*i++,d=*i++;if(t<=c)return b+(d-b)*S(a,c,t);a=c;b=d;}return b;}
V lerp(V a,V b,float t){return a+(b-a)*t;}
struct Rig{
 V o,x,y,z;
 Rig(V p=v(),V a=X,V b=Y,V c=Z):o(p),x(a),y(b),z(c){}
 V dir(V p)const{return x*p.x+y*p.y+z*p.z;}
 V operator()(V p)const{return o+dir(p);}
 Rig at(V p)const{return Rig((*this)(p),x,y,z);}
 Rig scale(V p)const{return Rig(o,x*p.x,y*p.y,z*p.z);}
 Rig zoom(float f)const{return scale(v(f,f,f));}
 Rig rx(float r)const{return Rig(o,x,y*cosf(r)+z*sinf(r),z*cosf(r)-y*sinf(r));}
 Rig ry(float r)const{return Rig(o,x*cosf(r)-z*sinf(r),y,z*cosf(r)+x*sinf(r));}
 Rig rz(float r)const{return Rig(o,x*cosf(r)+y*sinf(r),y*cosf(r)-x*sinf(r),z);}
};
Frame f;
vector<Part> parts;
int LOD=0;
void mesh(Rig m,int shape,int mat,V color,int u,int h,Q a=q(),Q b=q(),Q c=q(),Q d=q(),float opt=0){
 if(LOD&&shape!=6){u=max(6,u>>LOD);h=max(4,h>>LOD);}
 parts.push_back({Qv(m.o),Qv(m.x),Qv(m.y),Qv(m.z),a,b,c,d,Qv(color,opt),q(shape,mat,u,h)});
}
void egg(Rig m,V size,int mat,V color,float opt=0,int n=32,Q a=q()){mesh(m.scale(size),0,mat,color,n,n/2,a,q(),q(),q(),opt);}
void ball(Rig m,float size,int mat,V color){egg(m,v(size,size,size),mat,color,0,16);}
void tube(Rig m,V a,V b,V c,V d,Q radii,int mat,V co,int u=14,int h=14,float opt=0){
 mesh(m,1,mat,co,u,h,Qv(a,radii.x),Qv(b,radii.y),Qv(c,radii.z),Qv(d,radii.w),opt);
}
void rod(Rig m,V a,V b,float a1,float a2,int mat,V co,float bulge=0){
 tube(m,a,lerp(a,b,.27),lerp(a,b,.73),b,q(a1,a1+bulge,a2+bulge,a2),mat,co,16,6);
}
void ring(Rig m,float r,float w,int mat,V co,int u=96){mesh(m,2,mat,co,u,12,q(r,w));}
float rnd(int k){unsigned a=k*2654435761u;a=(a^(a>>16))*0x7feb352du;a=(a^(a>>15))*0x846ca68bu;return ((a^(a>>16))>>8)*5.9604645e-8f;}
V red=v(.893,.113,.043),tang=v(1,.26,.062),cream=v(1,.61,.28),lip=v(.135,.016,.014),dark=v(.041,.012,.012),brass=v(.86,.448,.119),bronze=v(.33,.129,.046),jade=v(.03,.215,.208);
void bell(Rig r,float ang){
 mesh(r,3,3,brass,208,82);
 // Braid, rivet heads and a hand-seated cast edge.
 for(int h=0;h<3;h++)mesh(r,11,13,v(.317+.046*h,.099+.033*h,.034),328,9,q(h*tau/3));
 for(int h=0;h<16;h++){
  Rig t=r.ry(tau*(h+.29)/16).at(v(0,.116,1.247));
  egg(t,v(.042,.042,.028),3,brass,0,20);
 }
 for(int j=0;j<6;j++){
  Rig t=r.ry(.31*j-1.797).at(v(0,-.021,1.326));
  ball(t,.022,3,bronze);
 }
 ring(r.at(Y*.181),1.253,.017,3,brass,160);
 for(float y:{-.045f,.002f,.08f,.144f})ring(r.at(Y*y),y>.05f?1.26:1.292,y<0?.049:.016,3,y==.08f?bronze:brass,144);
 Rig k=r.at(Y*1.245);
 egg(k,v(.263,.09,.263),3,bronze);
 ring(k.at(Y*.055),.20,.024,3,brass);
 rod(k,Y*.048,Y*.172,.114,.107,3,bronze);
 egg(k.at(Y*.176),v(.145,.065,.145),3,brass);
 rod(k,Y*.236-X*.095,Y*.236+X*.095,.012,.012,3,dark);
 // hammer bridge and brass hinge
 Rig h=r.ry(-1.22);
 tube(h,v(0,1.36,0),v(0,1.47,.85),v(0,1.24,1.1),v(0,.904,1.36),q(.066,.068,.053,.068),3,bronze,18,28);
 Rig p=h.at(v(0,.904,1.36));
 for(int j=0;j<3;j++){
   ring(k.at(Y*(.066+.036*j)),.116,.015,3,brass,40);
 }
 egg(p,v(.154,.125,.124),3,bronze);
 for(int i:{-1,1}){egg(p.at(X*.153*i),v(.038,.084,.084),3,brass);
   rod(p,v(.188*i,-.04,-.028),v(.188*i,.04,.028),.009,.009,3,dark);}
 Rig w=p.rx(-ang);
 rod(w,v(),-Y*.842,.045,.035,3,bronze);
 for(int j=1;j<=5;j++)ring(w.at(-Y*(.11+j*.036)),.05,.013,3,brass,24);
 egg(w.at(-Y*.863),v(.155,.183,.166),3,v(.55,.252,.099),0,44);
 ring(w.at(-Y*.863),.16,.013,3,brass,48);
 ring(w.at(-Y*.69),.063,.026,3,brass,36);
 ring(w.at(-Y*.368),.041,.009,3,brass,36);
}
struct Pose {
 float x=0,z=0,scale=1,yaw=0,dy=0,rot=0,pitch=0,turn=0,shell=0,belltilt=0,hammer=.34;
 float gx=0,gy=0,shut=0,squint=0,worry=0,eye=0,smile=0,oh=0,blink2=0;
 float lift[2]={},open[2]={.2,.2},swing[2]={},reach[2]={},side[2]={};
 float step[6]={},raise[6]={},ant=0;
 int id=0;float grip=0,clamp=0,tap=0,knock=0;
};

void snail(Rig m,int id){
 V co=id==1?v(.024,.349,.41):id==2?v(.562,.262,.123):id==3?v(.211,.158,.277):v(.62,.263,.118);
 mesh(m.at(v(0,.437,-.243)).rz(.022*id).ry(-.26),5,8,co,156,51,q(id));
}
void cork(Rig c){
 mesh(c,7,9,v(.721,.324,.089),45,19);
}
void crab(Pose p,float t){
 float a=p.scale;p.dy-=.071;
 p.swing[0]+=.037*sinf(3.41*t+.206)*(1-p.grip)*(1-p.tap)*(1-p.clamp);
 p.eye+=.013*sinf(2.13*t-1.45);
 p.gx+=.014*sinf(6.71*t+2*p.id);p.gy+=.015*cosf(4.7*t+p.id);
 p.pitch+=.015*sinf(2.846*t+p.id);
 p.shell+=.019*cosf(2.84*t+.2)*(1-p.grip);
 p.belltilt+=.017*sinf(3.021*t-.46);
 Rig base=Rig(v(p.x,0,p.z)).ry(p.yaw).zoom(a);
 Rig body=base.at(v(0,.814+p.dy,.16)).rz(p.rot).rx(p.pitch).ry(p.turn);
 float embrace=W(103.337,104.893,106.236,107.554,t);
 if(!p.id)body.o.x-=.126*embrace;
 if(p.id==1)body.o.x+=.05*embrace;
 Rig head=body.at(Z*.38);
 Rig home=base.at(v(0,1.03+p.dy*.87,-.49)).rz(p.shell).rx(-.144+p.belltilt);
 V co=p.id==0?red:p.id==1?v(1,.389,.059):v(.627,.152,.071);
 if(!p.id)bell(home,p.hammer);else snail(home,p.id);
 V plug=home.ry(-1.22)(v(0,.082,1.496));
 V ballpos=home.ry(-1.22).at(v(0,.904,1.36)).rx(-p.hammer)(-Y*.863);
 V corkpos=v(8.61,.171,.582);
 float corkangle=.17;
 if(!p.id){
  V lifted=base(v(-1.47,1.154,.957));
  corkpos=lerp(corkpos,lifted,S(37.685,38.86,t));
  corkpos=lerp(corkpos,plug,S(39.249,40.451,t));
  corkangle+=.649*W(37.71,38.85,39.28,40.46,t);
  float toss=S(74.54,75.063,t);
  corkpos=lerp(corkpos,v(19.02,1.42,.81),toss);
  float d=sat((t-75.06)/.572);
  corkpos+=v(-1.39*d,1.92*d-3.16*d*d+.21*fabsf(sinf(12*(t-75.632)))*W(75.61,75.66,75.679,76.11,t),1.193*d);
  corkangle-=5.7*d;
  cork(Rig(corkpos).rz(corkangle).ry(-.04+.757*d));
 }
 auto inv=[&](V pt){V w=pt-body.o;return v(dot(body.x,w),dot(body.y,w),dot(body.z,w))/(a*a);};
 egg(body.at(v(0,-.05,-.33)),v(.873,.508,.94),1,co,0,44);
 egg(head,v(.847,.509,.537),1,co,1.86,112,q(.09,.06));
 // A cream edge to the underside of the carapace
 egg(body.at(v(0,-.227,.082)),v(.711,.28,.661),1,v(.984,.341,.103),0,58,q(.09,.03));
 for(int j=0;j<2;j++){
  float s=j?1:-1;
  for(int n=2;n>=0;n--){
   int i=n*2+j;
   float u=p.raise[i],off=p.step[i];
   V root=v(s*(.50-.055*n),.662+p.dy,.29-.40*n);
   V knee=v(s*(1.041+.065*n+.4*s*off),.96-.082*n+p.dy*.56+u*.75,.48-.69*n);
   V ankle=v(s*(1.426+.124*n+.75*s*off),.47-.03*n+u,.61-.76*n);
   V tip=v(s*(1.582+.203*n)+off,-.043+u,.766-.82*n);
   if(p.id==1&&j){
    // The nearest foot folds back to make space for the big claw.
    knee.z-=.493*embrace;ankle.z-=.633*embrace;tip.z-=.849*embrace;
    float change=g(103.731,.168,t)+g(107.097,.174,t);
    ankle.y+=.219*change;tip.y+=.274*change;
    tip.x+=.197*embrace;
   }
   if(p.id<=1)f.feet[p.id*6+i]=Qv(base(tip),p.scale);
   V d=normalize(tip-ankle);
   // Flex the joints as the far foot reaches. The planted toe remains fixed.
   float extension=length(tip-root);
   knee.y+=.206*(1.468+.223*n-extension);
   ankle.y-=.077*(extension-1.495);
   knee.x-=.108*off;
   ankle.x+=.113*s*u;
   float r=.133-n*.009;
   rod(base,root,knee,r*1.14,r*.95,1,co,.042);
   ball(base.at(knee),r*1.03,1,tang);
   rod(base,knee,ankle,r*.86,r*.76,1,co,.052);
   ball(base.at(ankle),r*.812,1,co);
   tube(base,ankle,ankle+d*.16,tip-d*.107+v(s*.056,0,0),tip,q(r*.77,r*1.09,r*.49,.023),1,tang,16,14,.6);
  }
  // pincers
  V root=v(s*.59,-.078,.234);
  float big=j?.87:1.04;
  V hand=v(s*(.953+p.side[j]),-.201+p.lift[j],.946+p.reach[j]);
  float angle=-s*(.16+p.swing[j]);
  if(!j){
   if(!p.id){
    angle=angle*(1-p.grip)+p.grip*(2.766-3.03*W(37.698,38.951,74.989,75.768,t));
    angle+=p.clamp*(-.18-angle);
    V dir=Rig().rz(angle).dir(Y*.434);
    hand=lerp(hand,inv(corkpos)-dir+v(0,.018,.048),p.grip);
    hand=lerp(hand,inv(ballpos)-dir+Z*.094,p.clamp);
   }
   if(p.id==1){
    angle-=.578*p.tap;
    hand=lerp(hand,v(-1.864+.437*p.knock,.192,-.436+.221*(1-p.knock)),p.tap);
   }
  }
  if(p.id==1&&!j){
   float grab=W(96.634,97.294,97.57,98.217,t);
   V pt=hand+Rig().rz(angle).ry(.26).dir(v(0,.476,-.046)*big);
   float up=W(96.613,96.893,96.967,97.264,t)*.288+W(97.591,97.823,97.851,98.216,t)*.313;
   angle+=grab*(2.974-angle);
   V fore=inv(v(9.012,.131,1.57));
   hand=lerp(pt,fore,grab)+up*Y-Rig().rz(angle).ry(.26).dir(v(0,.476,-.046)*big);
  }
  V elbow=lerp(root,hand,.52)+v(s*.277,-.145,-.17);
  rod(body,root,elbow,.132,.146,1,co,.036);
  ball(body.at(elbow),.146,1,co);
  rod(body,elbow,hand,.111,.161,1,tang,.038);
  Rig palm=body.at(hand).rz(angle).ry(-s*.26).zoom(big);
  if(!j&&p.id==1){
   Rig stone=palm.at(v(0,.476,-.046)).rz(-.41);
   if(t>90.738&&t<97.548){
    float u=sat((t-90.738)/.62);
    float roll=S(91.107,92.916,t);
    float lift=1.101*u-1.546*u*u;
    V rock=v(7.818+.427*u+.767*roll,.549+lift,1.427+.142*u);
    rock.y+=.041*W(91.756,94,94.992,96.217,t);
    rock=lerp(rock,stone.o,S(97.412,97.548,t));
    V pt=lerp(stone.o,rock,S(90.738,90.94,t));
    stone=Rig(pt).rz(-.23-3.61*u-2.49*roll-.661*S(96.32,97.423,t)).zoom(a);
   }
   egg(stone,v(.199,.266,.176),6,v(.024,.043,.074),0,36,q(.066));
   ring(stone.scale(v(1,1,.899)),.192,.021,1,v(1,.657,.169),40);
  }
  egg(palm,v(.309,.287,.24),1,co,0,56,q(.09));
  for(int h=0;h<11;h++){
   float t=h*.185-.921;
   V at=v(s*.283*cosf(t),.254*sinf(t),.083);
   float r=.011+.018*rnd(h*91+j+864);
   egg(palm.at(at),v(r,r*.691,r),1,lerp(co,cream,.179+.491*rnd(j+h+88)),0,12);
  }
  float gap=p.open[j]+(j==0?.054*p.grip:0);
  if(p.id==0&&j==0)gap+=.166*g(41.213,.182,t)+.127*g(74.89,.153,t);
  for(int h:{-1,1}){
   float k=h*s;
   float thick=h==1?.163:.119;
   Rig finger=palm.at(v(k*.125,.093,.008)).rz(-k*gap);
   tube(finger,v(),v(k*.139,.198,0),v(k*(h==1?.103:.069),.416,-.019),v(-k*.104,h==1?.517:.431,-.034),q(thick*1.07,thick*1.33,thick*.65,.009),1,h==1?co:tang,26,23,.94);
   for(int l=0;l<3;l++)ball(finger.at(v(k*(.004+.006*l),.155+.066*l,.007)),.038-l*.004,1,cream);
  }
  // cheek and spots
  for(int h=0;h<10;h++){
   float x=s*(.291+.267*rnd(h+43*j)),y=.061+.151*rnd(32+h*3+j);
   float z=.537*sqrtf(1-powf(x/.847,2)-powf(y/.509,2));
   float rr=(h<4?.015:.008)+.013*rnd(349+h);
   egg(head.at(v(x,y,z+.009)).ry(x*.85).rx(-y*1.34),v(rr,rr*.91,rr*.453),1,lerp(cream,co,.2*rnd(h+14)),0,16);
  }
  if(t>=89.&&t<115.&&p.id<2){
   float wet=W(89.67,90.37,97.867,107.012,t);
   for(int k=0;k<2;k++){
    float x=s*(.362+.222*rnd(103+j*11+k*3+p.id));
    float u=S(93.619+k*1.422,98.469+k*1.887,t);
    float y=.095-.091*k-.21*u;
    float z=.537*sqrtf(max(.018f,1.f-(x/.847f)*(x/.847f)-(y/.509f)*(y/.509f)));
    float rad=(.019+.019*rnd(k+113*j+93))*wet;
    egg(head.at(v(x,y,z+.005)),v(rad,rad*1.311,rad),12,v(.342,.092,.043),0,16);
   }
  }
  float e=p.eye+s*(.041+.031*p.worry);
  V ct=v(s*(.385+.035*p.squint),.592+e+.02*sinf(3*t+j)-.086*p.shut,.271+.035*s);
  tube(head,v(s*.333,.125,0),v(s*.35,.29,.13),ct-Y*.12,ct,q(.178,.146,.151,.215),1,co);
  float radius=(j?.334:.351)*(1+.027*(p.id==1));
  Rig orbit=head.at(ct).zoom(radius);
  V gaze=normalize(v(p.gx-.117*s,p.gy,.974));
  // Direction in world space follows the carapace as it turns.
  gaze=normalize(lerp(gaze,normalize(head.dir(gaze)),.563));
  float dilation=.017*p.worry+.051*p.oh+.027*f.weather.y+.018*p.smile-.018*p.squint;
  egg(orbit,v(1,1,1),2,v(1,.861,.617),dilation,96,Qv(gaze,p.id));
  float blink=sat(p.shut+p.blink2*s);
  for(int lid:{-1,1}){
   float edge=(lid>0?1.014-.56*p.squint:-.978+.28*p.squint-.21*p.smile);
   edge=edge*(1-blink)+.036*blink;
   Rig lidrig=orbit.rz(s*(-.097-.312*p.worry+.32*p.squint));
   mesh(lidrig,4,1,co,80,23,q(edge,lid,0));
   mesh(lidrig,4,1,lid>0?lip:tang,80,6,q(edge,lid,1));
   mesh(lidrig,4,14,lid>0?co:tang,80,7,q(edge,lid,2));
  }
  // feelers
  V ar=v(s*.174,.066,.5);
  V at=v(s*(.527+.085*sinf(t*3+j)),.082+.065*sinf(t*4.4+3*j)+p.ant,.792);
  tube(head,ar,ar+v(s*.09,.031,.22),at+v(-s*.19,.132,.04),at,q(.023,.018,.011,.007),1,tang,10,19);
  egg(head.at(at).rz(-s*.931),v(.02,.03,.02),1,cream,0,18);
 }
 float joy=sat(p.smile);
 float open=sat(p.oh+.49*joy*joy);
 float mw=.173+.084*fabsf(p.smile)-.084*p.oh;
 float my=-.123-.033*joy;
 Q pose=q(mw,my,p.smile*(1-p.oh),open);
 mesh(head,12,15,lip,52,12,pose);
 for(int j:{-1,1})mesh(head,13,16,j==1?v(.197,.035,.022):v(.705,.119,.048),48,9,pose,q(j));
}
float strike(float t,float k){
 float d=t-k;
 if(d<0)return .326+.18*g(-.31,.18,d)-.244*S(-.268,0,d);
 return .326-.246*expf(-4.9*d)*cosf(20*d);
}
Pose opening(float t){
 Pose p;
 float shift=S(.42,2.17,t),dip=g(2.206,.118,t),jump=g(2.46,.13,t);
 p.x=-.35+.61*shift;
 p.dy=.081*g(1.39,.79,t)-.122*dip+.126*jump-.078*S(3.21,4.24,t)+.014*sinf(t*4);
 for(int i=0;i<6;i++){

  if(i==1){p.raise[i]=.407*W(.21,1.09,1.72,2.126,t);p.step[i]=.424*S(.66,1.78,t)-.145*shift-.109*g(1.022,.171,t);}
  else {
   float u=i==0?0:((i==2||i==5)?W(.9,1.25,1.25,1.60,t):W(1.56,1.82,1.82,2.08,t));
   float d=(i==2||i==5)?S(.93,1.56,t):S(1.56,2.08,t);
   p.step[i]=(i==0?.26:.086)-.61*shift+(i==0?0:.52*d);p.raise[i]=.118*u;
  }
 }
 p.rot=.075*g(1.14,.78,t)-.138*dip+.075*jump-.042*S(3.2,4,t);
 p.shell=.068*g(1.36,.7,t)-.158*g(2.28,.166,t)+.088*g(2.57,.13,t);
 p.hammer=strike(t,2.33333);
 p.gx=keys(t,{0,.38,.46,.68,1.63,.594,1.76,.3,2.19,.33,2.41,-.266,2.98,-.29,3.09,-.79,3.63,-.73,3.762,-.29,4.62,-.27,4.75,.65});
 p.gy=keys(t,{0,-.211,.46,-.399,1.64,-.399,1.81,-.188,2.25,-.208,2.45,.057,3,.079,3.12,.3,3.72,.246,3.851,.068,4.54,.079,4.74,.01});
 p.squint=.56*W(-1,0,1.86,2.27,t)+.29*S(3.63,4.25,t);
 p.shut=g(.353,.075,t)+g(2.183,.072,t)+g(3.71,.093,t);
 p.worry=.6*W(.19,.9,1.92,2.3,t)+.74*S(3.1,3.69,t);
 p.eye=.09*jump-.106*S(3.33,4.11,t);
 p.turn=.193*W(-.1,.75,2.16,2.53,t)-.164*W(3,3.46,3.8,4.2,t);
 p.smile=-.37+.89*g(1.908,.321,t)-.338*S(3.24,3.9,t);
 p.oh=W(2.26,2.42,2.86,3.23,t);
 p.lift[1]=.273*g(1.371,.69,t)-.072*dip+.21*jump;
 p.swing[1]=.24*g(1.2,.66,t);
 p.lift[0]=-.068*g(1.75,.7,t)+.219*jump+.115*S(3.38,4.1,t);
 p.open[0]=.139+.418*jump; p.open[1]=.11+.368*jump;
 float hesitate=g(1.28,.177,t);
 p.dy-=.054*hesitate;
 p.raise[1]+=.081*g(.964,.164,t)-.084*hesitate;
 p.lift[1]+=.121*hesitate;p.open[1]+=.236*hesitate;
 p.eye+=.091*hesitate-.04*W(3.17,3.48,3.647,3.82,t);
 p.ant=.215*jump-.114*S(3.2,4.3,t)+.096*hesitate;
 p.hammer+=.079*g(1.122,.161,t)-.077*g(1.471,.181,t);
 p.smile-=.319*hesitate;
 p.blink2=.126*g(3.73,.083,t);
 p.swing[0]+=.091*S(3.73,4.16,t);
 p.lift[0]+=.084*g(3.36,.162,t);
 p.shell+=.062*g(.662,.322,t)-.057*g(1.346,.274,t);
 return p;
}
void camera(V eye,V aim,float width,float stop,V focus){
 V fw=normalize(aim-eye),rt=normalize(cross(fw,Y)),up=cross(rt,fw);
 f.eye=Qv(eye,dot(fw,focus-eye));f.rt=Qv(rt,width*.5/length(aim-eye));f.up=Qv(up,stop);f.fw=Qv(fw);
}
#include "move.h"
#include "lens.h"
#include "contacts.h"
#include "shore.h"
