void beach(float t){
 V basalt=v(.061,.095,.104);
 // distant sea stacks and eroded headland
 for(int i=0;i<31;i++){
  float s=3.76+10.873*rnd(619+i);float x=211*rnd(i+166)-80;
  if(x>-8&&x<30)x-=45;
  mesh(Rig(v(x,-.28,-33-61*rnd(i+313))).ry(x).rz(.26*sinf(x)).scale(v(s,s*(.598+.826*rnd(i+34)),s*.666)),8,6,basalt,48,23,q(.36,i));
 }
 for(int i=0;i<98;i++){
  float s=.33+3.73*rnd(i+26);float x=91*rnd(i+167)-30;
  if(x>-8&&x<18)s*=.146;
  mesh(Rig(v(x,-.419,-12-24*rnd(i+313))).ry(x).rz(.3*sinf(x)).scale(v(s,s*rnd(i+34)*1.27+.24,s*.67)),8,6,basalt,26,18,q(.23,i));
 }
 for(int i=0;i<988;i++){
  float x=48*rnd(i*23)-9,z=19*rnd(i+43)-12;float s=.021+powf(rnd(i+181),6)*.58;
  if(shotNo(t)==17&&x>3&&x<9&&z>1.68)z+=4.;
  if(z>-2.59&&z<1.92)s*=.115;
  if(z>3.45)s*=.66;
  egg(Rig(v(x,-.011,z)).ry(i).rz(.31*sinf(i)),v(s,s*.541,s*.721),6,lerp(v(.041,.042,.05),v(.48,.24,.14),rnd(392+i)),0,12,q(.117));
 }
 Rig head(v(26.07,0,-5.5));
 mesh(head,9,6,v(.098,.087,.087),118,89,q());
 for(int j=0;j<57;j++){
  float u=PI*rnd(j+68);
  V at=v((6.71+1.61*rnd(j+625))*cosf(u),6.36*sinf(u),.25+1.34*rnd(11+j));
  float r=.439+1.01*rnd(462+j);
  mesh(head.at(at).ry(.377*sinf(j)).rz(.1*sinf(j*.232)).scale(v(r*1.59,r*.977,r)),8,6,v(.116,.097,.079),21,15,q(.129,j));
 }
 for(int k=0;k<274;k++){
  float x=-11+52*rnd(k+723),z=(k%3==1?1:-1)*(5.667+4.571*rnd(k+441));
  if(shotNo(t)==17&&x>3&&x<9&&z>1.6)z+=4.;
  if(shotNo(t)==26&&x>11&&x<19&&z>3)z+=5.73;
  float w=.051+.094*rnd(k+711);
  Rig m=Rig(v(x,-.15,z)).ry(k);
  float wind=.23*sinf(2.6*t-x*.671+z);
  for(int j=0;j<3;j++){
   float y=.276+.497*rnd(k*3+j+220);
   mesh(m.ry(1.63*j+k*.418),14,10,lerp(v(.064,.103,.019),v(.292,.351,.071),rnd(k+173)),5,16,q(w,y,wind,k+j));
  }
 }
}
void garden(float t){
 // Individual nacre chips, spiral fragments, fronds and seastars sit along the wrack line.
 for(int i=0;i<730;i++){
  float x=-5+38*rnd(i+741),z=-5+10*rnd(i*7+123);
  float size=.018+.087*powf(rnd(i*9+71),3);
  float h=rnd(i+925);
  if(fabsf(z-.13f)<1.96)size*=.43;
  mesh(Rig(v(x,-.011,z)).ry(i*5.132).rz(.37*h).zoom(size),15,17,lerp(v(.38,.156,.081),v(.998,.763,.524),h),12,6,q(h));
 }
 for(int i=0;i<32;i++){
  float x=-6+37*rnd(i+344),z=(i%2?-1:1)*(2.68+2.36*rnd(i*7+621));
  float scale=.174+.263*rnd(i+541);
  V ink=lerp(v(.743,.135,.042),v(.869,.433,.034),rnd(i*789+33));
  Rig r=Rig(v(x,.011,z)).ry(i*4.11).zoom(scale);
  egg(r,v(.283,.136,.289),1,ink,0,12);
  for(int k=0;k<5;k++){
   Rig a=r.ry(k*1.2566);
   tube(a,v(.0,0.,.133),v(.114,.027,.39),v(.027,.061,.847),v(-.087,.052,1),q(.179,.167,.081,.023),1,ink,9,9);
   ball(a.at(v(.061,.174,.457)),.042,1,cream);
  }
 }
 for(int i=0;i<218;i++){
  float x=-7+43*rnd(i+376),z=(i%2?-1:1)*(3.56+2.16*rnd(i+617));
  if(z<0&&x>0&&x<13)x-=10;
  float s=.156+1.131*powf(rnd(i+743),2);if(z>0)s*=.21+.74*S(18.6,23.15,x);
  Rig cluster=Rig(v(x,-.049,z)).ry(i);
  mesh(cluster.scale(v(s,s*.599,s*.872)),8,6,v(.091,.079,.076),20,12,q(.168,i));
  for(int j=0;j<5;j++){
   Rig at=cluster.at(v(0,s*(.439+.221*rnd(i+515+j)),s*.334));
   egg(at.ry(1.653*j).at(X*(.31*s)).rz(-.48),v(.115,.183,.06)*s,17,v(.192,.136,.094),0,12);
  }
 }
}
void world(float t,bool cover=false){
 parts.clear();f={};
 float mist=W(54.185,59.74,99.64,109.73,t),gold=S(100,117,t);
 f.weather=q(t,mist,gold,W(78.1,87.5,91.5,98,t));
 V sun=normalize(v(-.618+.287*gold,.412-.186*gold,-.739-.17*gold));V r=normalize(cross(sun,Y));
 f.light=Qv(sun);f.sx=Qv(r);f.sy=Qv(cross(r,sun));
 Pose a=hero(t),b=little(t);
 shoot(t,a,b);
 // Cut away at the edge of the close-up
 if(shotNo(t)==0)b.x-=.51;
 if(shotNo(t)==6)a.x+=1.46;
 f.water=q(-.035+.009*sinf(t*.61),-5.144+1.77*sinf(.761*t)+6.81*W(85.47,90.831,91.8,98.6,t),-13.77+10.654*W(82.31,90.609,91.31,95.97,t),W(82.4,87.59,87.81,89.967,t));
 f.hero=q(a.x,a.z,1, t<56?a.x:21);
 f.baby=q(b.x,b.z,b.scale,t<59?b.x:max(b.x,6.617f));
 crab(a,t);if(shotNo(t)==17)b.x-=7.42;
 if(shotNo(t)==26&&t<96.333333f)b.x-=6.6;
 crab(b,t);
 if(t>82&&t<93){
  for(int i=0;i<1853;i++){
   float x=2.13+20.117*rnd(i+411);
   float u=fmodf(rnd(717+i)+t*(1.016+.347*rnd(i+19)),1.f);
   float roll=S(86.37,89.115,t+.916*sinf(x*.392)+.23*sinf(x*1.23));
   float amp=f.water.w*(1.-.381*roll);
   float drift=sinf(x*.593+1.842)+.418*sinf(x*1.201-1.29*t);
   float z=f.water.z+.44*sinf(x*.648-t*1.03)-1.1+f.water.w*(.741*drift+.187*sinf(x*3.921-t*2.56));
   float y=.654+amp*(3.788+.591*drift+.487*sinf(x*.527+.98*t)+.168*sinf(2.1*x-t*1.3));
   float size=(.008+.037*powf(rnd(256+i),2.f))*(.5+amp*.57)*W(0,.18,.72,1,u);
   V pt=v(x+(.16+1.16*rnd(i+32))*u,y+(.511+rnd(i+51)*4.29)*u-6.76*u*u,z+1.34*amp+roll*amp*1.84+(1.54+rnd(i+615))*u);
   egg(Rig(pt),v(size,size*1.311,size),11,v(.646,.921,1),0,6);
  }
 }

 // Short, staggered tongues of white water at the lip and the foot of the arch.
 if(t>=84.&&t<89.){
  for(int i=0;i<928;i++){
   float x=3.21+17.84*rnd(i*11+1432);
   float d=86.482+.976*sinf(x*.393)+.292*sinf(x*1.52)+1.67*rnd(i+22);
   float u=sat((t-d)*.762);
   float sp=4*u*(1-u);
   float z=f.water.z+1.6+.763*sinf(.693*x)+u*(1.853+rnd(i+277));
   float y=sp*(.281+rnd(i+17)*1.423);
   float size=sp*(.004+.027*rnd(i+1));
   egg(Rig(v(x+.744*u,y,z)),v(size,size*(1.71+.58*sinf(x)),size),11,v(.268,.631,.718),0,7);
  }
 }
 if(t>=89&&t<91.75){
  // A rush of spray knocks the pebble free, and a smaller fan follows its impact.
  for(int i=0;i<403;i++){
   bool ricochet=i>=232;
   float start=ricochet?91.285:90.441;
   float u=sat((t-start-.10*rnd(i+1))/(.24+.36*rnd(71+i)));
   float sp=4*u*(1-u);
   float d=rnd(3*i+651)*tau;
   V orig=ricochet?v(8.339,.114,1.572):v(7.548,.074,1.321);
   V pos=orig+v((.423*cosf(d)+.28)*u,sp*(.156+.549*rnd(i*7))*(ricochet?.52:1),u*(.177+.636*sinf(d)));
   float rad=(.002+.011*powf(rnd(187+i),2.f))*sp;
   egg(Rig(pos).rz(d+u*1.508),v(rad,rad*1.836,rad),i%5==1?11:12,v(.147,.327,.372),0,7);
  }
 }
 if(t>=89.&&t<97.5){
  for(int i=0;i<221;i++){
   int j=i%12;
   Q ft=f.feet[j];float age=fmodf(rnd(i+39)+3.21*t,1.f);
   float height=ft.w*(.073+.323*rnd(i+678))*4*age*(1-age);
   float swell=W(89.34,90.77,92.89,95.847,t);
   float size=(.003+.018*rnd(29+i))*ft.w*sinf(age*PI)*swell;
   V point=v(ft.x,.076+height*swell,ft.z)+v(sinf(i),0,cosf(i))*(.13+.183*age);
   egg(Rig(point),v(size,size*1.61,size),12,v(.012,.063,.121),0,8);
  }
 }
 LOD=1;if(!cover)for(int j=0;j<3;j++)crab(herd(j,t),t);
 LOD=0;
 beach(t); garden(t);flecks(t);
 mesh(Rig(),6,7,cream,434,288);
}
