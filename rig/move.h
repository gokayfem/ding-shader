#include "events.h"
int shotNo(float t){int k=0;while(k<32&&t>=cuts[k+1])k++;return k;}
float slide(float t,float a,float b){
 float x=sat((t-a)/(b-a)),k=min(.26f,.34f/(b-a));
 return (x<k?.5f*x*x/k:x>1-k?1-k-.5f*(1-x)*(1-x)/k:x-.5f*k)/(1-k);
}
void travel(Pose &p,float t,float a,float b,float amount,float stride=.856){
 p.x+=amount*slide(t,a,b);
 if(t<a||t>b)return;
 int loops=std::max(1,int(roundf(fabs(amount)/p.scale/stride)));
 float period=(b-a)/loops;
 float phase=(t-a)/period;
 // The transfer starts in the shoulder, while the shell lags behind.
 phase+=.029*sinf(phase*PI)*sinf(a);
 float base=slide(t,a,b);
 float weight=W(a,a+.215,b-.26,b,t),cyc=tau*phase;
 for(int i=0;i<6;i++){
  float start=((i+i/2)%2)*.5+.086*(i/2);
  float j=floorf(phase-start);
  float t1=a+period*(start+j),t2=t1+period;
  float step=S(0,.448,phase-start-j);
  float x1=slide(t1-.277*period,a,b),x2=slide(t2-.277*period,a,b);
  float pos=x1+(x2-x1)*step;
  float lock=W(a,a+.208,b-.17,b,t);
  p.step[i]=(pos-base)*amount/p.scale*lock;
  float arc=sinf(PI*step);
  p.raise[i]=(.211+.047*sinf(a+i*2.73))*(arc+.08*sinf(step*tau))*weight;
 }
 p.dy+=weight*(.052-.057*cosf(2*cyc+1.01)+.018*sinf(cyc+.51)-.016*cosf(4*cyc+.63));
 p.turn+=.053*weight*sinf(cyc+.51);
 p.pitch+=.034*weight*cosf(2*cyc+.67);
 p.eye+=.026*weight*cosf(cyc-.6);
 p.rot+=.053*weight*sinf(cyc)*copysignf(1,amount);
 p.shell+=.096*weight*sinf(cyc-1.087);
 p.shell+=.076*g(b-.137,.179,t)*copysignf(1,amount);
 p.belltilt+=.046*weight*cosf(2*cyc-.814);
 for(int i=0;i<2;i++){
  p.lift[i]+=weight*(.089+.117*sinf(cyc+i*PI-.66));
  p.swing[i]+=weight*(.17+.138*cosf(cyc+i*PI-.44));
  p.reach[i]+=weight*.118*cosf(cyc+i*PI);
 }
 p.ant+=weight*.079*sinf(2*cyc-.7);
}
float blinks(float t,initializer_list<float> list){
 float a=0;for(float x:list)if(fabsf(x-t)<.41)a+=1.16*g(x,(x<t?.103:.073),t);
 return sat(a);
}
Pose hero(float t){
 if(t<5)return opening(t);
 Pose p;
 p.x=.26;
 travel(p,t,6.91,9.376,3.24);
 travel(p,t,17.27,20.15,1.89,.722);
 travel(p,t,26.44,30.18,4.8,1.);
 travel(p,t,44.3,45.42,.76);
 travel(p,t,46.51,49.99,5.92,1.109);
 travel(p,t,50.12,55.75,4.13);
 travel(p,t,76.89,80.64,-3.08);
 travel(p,t,84.29,87.95,-2.68);
 travel(p,t,91.95,92.87,-.631);
 travel(p,t,114.66,120.6,5.165,1.1);
 p.dy+=.018*sinf(t*3.85)+.008*sinf(t*7.1);
 p.eye=.019*cosf(t*3.85+.45);p.smile=-.36;
 p.shut=blinks(t,{5.66,7.48,9.21,12.815,14.83,16.36,17.43,19.39,21.61,25.89,26.61,28.15,30.22,34.24,35.722,36.6,38.86,40.06,42.34,43.8,45.17,46.27,48.63,53.61,55.74,60.6,64.52,68.208,69.936,71.8,73.88,76.42,77.47,79.13,80.46,82.61,85.29,87.,88.69,91.817,92.877,94.523,96.46,98.3,99.289,100.71,102.81,105.38,107.426,108.76,110.25,111.71,113.208,114.54,116.16,117.87,119.27});
 p.blink2=.068*p.shut;
 if(t<12.5){
  float start=W(5.214,5.661,6.521,7.114,t);
  p.gx=.649-1.159*W(5.123,5.39,5.93,6.137,t);p.worry=.78;p.squint=.17+.67*S(9.1,9.49,t);
  p.rot+=.11*start;p.dy-=.096*start;p.lift[0]+=.176*start;
  p.lift[1]+=.242*W(6.228,6.57,7.122,7.618,t);
  p.smile=-.43+.661*g(6.54,.37,t);p.ant-=.033*start;
 }
 else if(t<16){
  float cover=W(12.83,13.433,14.76,15.62,t);
  p.gx=keys(t,{12.51,.818,13,.47,14,.32,14.16,.71,14.83,.74,15.16,-.83});
  p.gy=.21*S(14.8,15.2,t);p.worry=.81;p.smile=-.8;
  p.rot=-.124*cover;p.dy-=.127*cover;
  for(int j:{0,1}){
   float c=j?cover*(1-.57*S(13.68,14.29,t)):cover;
   p.lift[j]=.674*c;p.side[j]=-.574*c;p.swing[j]=-.21*c;p.reach[j]=.214*c;p.open[j]=.24-.23*c;
  }
  p.shut=sat(p.shut+W(13,13.28,13.748,14.016,t));p.blink2=-.483*cover;
  p.squint=.618*S(14.88,15.61,t);p.turn=-.197*S(15,15.55,t);
 }else if(t<26){
  p.gx=keys(t,{16,-.718,17.4,-.71,17.61,.464,19.35,.434,19.48,-.7,20.77,-.71,21.32,.56,21.58,.87,21.82,-.53});
  p.gy=p.gx*-.225;
  p.clamp=W(16.17,17.112,20.96,21.48,t);p.open[0]=.25-.213*p.clamp;
  p.eye+=.071*g(17.013,.234,t);p.oh=.618*W(16.449,16.825,17.08,17.53,t);
  p.lift[1]+=.232*g(18.799,.303,t)-.171*g(19.668,.341,t);
  p.squint=.63-.31*S(17.43,18.72,t);p.smile=-.42+.98*W(17.4,19.1,21.2,21.62,t);
  p.worry=-.62*W(16,16.6,17.45,17.98,t);
  p.dy-=.096*W(16.3,16.78,17.24,18.34,t);p.rot+=.084*p.clamp;
  p.lift[1]+=.19*p.clamp;p.swing[1]+=.269*p.clamp;
 }else if(t<34){
  float dash=W(26.3,26.63,29.91,30.48,t);
  p.gx=.531;p.gy=-.14;p.worry=-.71+.92*S(29.5,30.23,t);p.squint=.35+.317*dash;p.smile=-.811;
  float trip=g(29.253,.23,t);
  p.rot+=.313*trip-.175*dash-.159*g(29.72,.276,t);
  p.dy-=.069*trip;p.gy-=.295*trip;
  p.swing[1]+=.613*trip;p.swing[0]+=.281*trip;
  p.oh=.646*g(29.38,.25,t);
  p.shell-=.19*dash;p.oh+=.56*W(29.91,30.38,33.42,34,t);
  p.gx-=1.131*S(33.515,33.968,t);
  p.smile+=.42*S(33.517,33.931,t);
  p.lift[0]+=.36*dash;p.lift[1]+=.28*dash;
 }else if(t<42){
  p.gx=keys(t,{34,-.609,34.37,-.57,35.5,-.63,36,-.71,38,-.76,38.9,-.83,40,-.61,41.56,-.82});
  p.gy=keys(t,{34,-.37,34.39,-.64,35.69,-.62,36.2,-.5,37.51,-.678,38.86,-.091,39.51,.21});
  p.worry=.7*W(34,34.49,35.5,35.91,t)-.61*W(36.27,36.86,38.1,38.87,t);
  p.squint=.71*W(34.23,34.78,35.42,35.8,t)+.42*W(36.6,37.22,38.33,38.78,t);
  p.oh=.579*W(35.61,35.96,36.33,36.66,t);
  p.turn=-.224*W(34,34.62,36.51,37,t);
  p.smile=-.41+1.124*S(35.774,36.76,t);
  p.dy-=.183*W(36.61,37.322,37.762,38.69,t);
  p.rot+=.177*W(36.71,37.48,37.81,38.717,t);
  p.grip=W(36.41,37.542,40.9,41.774,t);p.open[0]=.119+.249*g(37.24,.22,t);
  p.belltilt+=.046*g(40.586,.139,t);
 }else if(t<57){
  float brace=W(42.63,43.31,45.4,45.811,t);
  p.gx=keys(t,{42,-.82,42.69,-.702,42.86,.464,43.571,.6,43.864,.58,45.2,.5,45.375,-.794,46,-.76,46.3,.59,54.94,.67,55.47,-.49});
  p.gy=.221-W(42.8,43.13,45.11,45.48,t)*.54-.31*W(46.24,46.52,55.47,56,t);
  p.shut=sat(p.shut+.867*W(44.74,44.981,45.25,45.43,t));
  p.squint=.39*brace;p.worry=.56*brace;
  p.smile=.234-.683*brace+.78*S(45.67,46.4,t)-1.515*S(55.28,56.15,t);
  p.lift[1]+=.243*brace+.278*g(46.38,.213,t);p.lift[0]+=.357*g(46.38,.213,t);
  p.dy+=.127*g(46.354,.216,t);p.raise[1]+=.31*W(43.671,44.028,44.317,44.968,t)-.123*g(44.47,.179,t);
  p.rot+=.118*brace;
  p.gx-=.988*W(48.12,48.384,48.62,48.792,t);
  p.dy-=.121*g(45.216,.101,t);
  p.smile+=.39*g(46.289,.157,t);
  p.lift[1]+=.281*g(47.281,.181,t)+.326*g(48.656,.183,t);
  p.open[1]+=.211*g(48.63,.21,t);
  p.lift[0]+=.361*g(48.04,.146,t);
  p.raise[1]+=.174*g(47.238,.175,t);
 }else if(t<76.5){
  p.gx=keys(t,{57,-.52,62.57,.71,63.12,-.71,66,-.56,67.032,-.86,68.64,-.76,68.82,.5,69.25,.45,69.456,-.662,70.41,-.76,70.646,-.39,71.61,-.281,71.854,-.879});
  p.gy=keys(t,{61,.17,63,-.58,66,-.5,67.12,.046,69.38,.058,69.613,-.225,70.39,-.18,70.713,.401,71.52,.369,71.832,.23});
  p.turn=-.23*W(62.4,63.39,70.55,71.67,t);
  p.oh=.78*W(66.87,67.29,69.24,69.92,t)+.46*g(70.86,.456,t);
  p.worry=.88-.962*S(71.425,71.92,t);p.squint=.26*W(69.5,70.14,70.46,70.7,t)+.642*S(71.42,72.12,t);
  p.eye+=.117*g(70.883,.374,t);p.dy+=.088*g(70.88,.4,t)-.094*W(71.5,72.14,74.12,74.93,t);
  p.lift[0]+=.226*W(70.84,71.421,72.85,73.32,t);
  float mimic=g(69.37,.097,t)+g(69.703,.093,t);
  p.lift[1]+=.357*W(68.831,69.209,70.317,71.344,t)-.121*mimic;
  p.swing[1]-=.474*W(68.94,69.22,70.493,71.223,t);
  p.open[1]=.328-.309*mimic;
  p.gy-=.131*mimic;p.ant+=.086*mimic;
  p.grip=W(73.04,73.897,75.19,75.874,t);p.open[0]=.115+.366*g(75.19,.212,t);
  p.rot+=.12*g(74.476,.256,t)-.096*g(74.893,.166,t);
 }else if(t<100){
  float quiet=W(79.48,80.5,83.13,83.72,t)+W(87.23,87.96,90.94,91.7,t)+W(93.08,93.82,99.18,100,t);
  p.gx=keys(t,{76,-.78,78.9,-.66,79.4,-.81,80.29,-.81,80.44,-.33,81.31,-.32,82.33,-.78,89,-.62,92,-.71,93.63,-.78,93.868,-.32,94.766,-.35,94.896,-.78,96.973,-.69,97.282,-.24,98.58,-.25,98.777,-.947});
  p.gy=keys(t,{76,.14,77.76,-.043,80.01,-.18,80.58,-.06,84,-.1,87,.14,88.74,.34,90,-.08,93.71,-.1,94.72,.12,95,-.15,97.331,-.19,98.42,-.52,98.8,.036,99.61,-.136});
  p.worry=.19+.658*quiet;p.squint=.523*(1-quiet);p.rot+=.117*quiet;
  p.turn=-.213+.16*quiet;
  p.lift[0]+=.231*quiet;
  p.ant+=.097*quiet;
  p.reach[0]+=.142*quiet;
  p.side[0]=.093*quiet;p.swing[0]+=.06*quiet;
  p.oh=.78*g(99.455,.38,t);
  float cold=W(87.06,88.119,92.217,94.614,t);
  p.lift[1]+=.169*cold;p.dy-=.081*cold;
  p.rot+=.071*cold;p.ant-=.096*cold;
  p.squint+=.141*cold;
  float sag=W(95.316,97.661,98.58,99.044,t);
  p.lift[0]-=.167*sag;p.squint+=.231*sag;p.pitch+=.191*sag;p.ant-=.17*sag;
  p.eye-=.09*sag;
  p.rot+=.071*g(98.818,.276,t);p.smile=-.56+1.29*S(99.361,99.81,t);
  p.dy-=.124*W(96.61,97.81,98.61,98.988,t);p.dy+=.145*g(98.932,.18,t);
 }else if(t<108.5){
  float hug=W(103.064,104.88,106.27,107.56,t);
  p.gx=-.678+.106*hug;p.gy=-.235-.102*hug;
  p.smile=.097+.915*S(101.46,103.61,t);p.worry=.812-.37*hug;
  p.turn=-.19;p.rot=.233*hug;p.dy-=.144*hug;
  p.dy-=.038*g(105.475,.289,t);p.shell+=.081*hug;
  p.shut=sat(p.shut+W(104.31,104.956,106,106.77,t));
  p.lift[0]+=.404*hug;p.side[0]-=.058*hug;p.swing[0]+=.719*hug;
  p.pitch+=.082*hug;
  p.reach[0]+=.253*hug;p.ant-=.082*hug;
  p.eye+=.049*g(106.91,.264,t);
  p.smile-=.297*g(107.251,.255,t);
  p.lift[1]+=.084*hug;p.side[1]-=.143*hug;p.swing[1]+=.521*hug;p.open[0]=.116;
 }else if(t<114.66){
  Pose a=opening(t-109.5);
  a.x=p.x-.226+a.x+.35;a.smile=.54+.442*S(111.7,112.1,t);a.oh=0;
  a.gx=keys(t,{108.5,-.76,109.21,-.71,109.411,.645,111.72,.583,111.97,-.72});
  a.gy=-.29;a.squint*=.47;a.worry=.22;
  if(t>114.1){
   float wink=1.18*g(114.705,.1,t);
   a.shut=.5*wink;a.blink2=-.486*wink;
   a.dy-=.078*wink;a.lift[0]+=.092*wink;
   a.gx+=1.17*S(114.79,114.99,t);
   a.turn-=.064*wink;a.squint+=.113*wink;
  }
  return a;
 }else{
  if(t<115){
   Pose a=opening(t-109.5);
   float k=1-S(114.66,115,t);
   p.dy+=k*a.dy;p.step[0]=k*a.step[0];p.step[1]=k*a.step[1];
   float wink=1.18*g(114.705,.1,t);
   p.shut=.5*wink;p.blink2=-.486*wink;
   p.dy-=.078*wink;p.lift[0]+=.092*wink+.115*k;
   p.turn-=.064*wink;p.squint+=.113*wink;
   p.rot+=a.rot*k;p.worry=.22*k;
   p.gy=-.29;
  }
  p.x+=.384;p.gx=.439-1.159*(1-S(114.79,114.99,t))-.976*W(115.61,115.96,116.73,117.01,t);p.gy=-.13-.16*(1-S(114.79,114.99,t));
  p.smile=.936;p.lift[1]+=.164;
 }
 p.hammer=.33+.022*sinf(t*5.2);
 for(float k:chimes){
  if(k<5)continue;
  float d=t-k;if(d<-.453||d>.53)continue;
  if(k<26.9||k>30.3||d>=-.23)p.hammer=strike(t,k);
  p.shell+=-.132*g(.04,.112,d)+.1*g(.205,.126,d);
  p.dy+=-.066*g(-.059,.101,d)+.076*g(.135,.127,d);
  if(k>76&&k<95){p.rot+=.117*g(-.092,.123,d);p.lift[1]+=.389*g(.136,.183,d);}
 }
 p.hammer+=(.535-p.hammer)*p.clamp;
 if(t>21.3&&t<21.94)p.hammer=strike(t,21.58333);
 float closed=W(39.347,40.354,74.46,74.865,t);
 p.hammer+=(.529-p.hammer)*closed;
 return p;
}
Pose little(float t){
 Pose p;p.scale=.505;p.id=1;p.x=-4.01;p.z=.839;
 travel(p,t,6.28,10.21,2.33,.901);travel(p,t,16.51,20.7,2.19);
 travel(p,t,26.69,31.371,3.796,.964);
 travel(p,t,53.42,58.63,2.321);travel(p,t,61.61,63.46,-.512);
 travel(p,t,83.17,88.81,2.31);travel(p,t,90.87,93.81,1.198);
 travel(p,t,99.44,103.97,2.925,.954);
 travel(p,t,107.16,108.443,-.936);
 travel(p,t,114.82,120.56,5.814,1.06);
 p.gx=.526;p.gy=.16;p.smile=.893;p.worry=.27;
 p.shut=blinks(t,{6.5,8.33,17,19.4,22.73,24.71,26.01,30.921,32.72,50.944,53.084,55.73,57.184,59.31,60.731,65.55,67.83,77.71,80.51,81.41,83.11,89.18,90.681,96.42,99.51,101.86,104.59,106.84,108.11,110.74,112.01,114.71,116.35,118.72});
 p.eye=.032*sinf(5*t+.314);p.dy+=.026*cosf(5*t)+.012*sinf(9*t);
 if(t>50&&t<101){
  p.smile=.66-1.32*S(51.87,53.75,t)+1.146*W(81,81.418,83.41,84.1,t)+1.45*S(99.79,101.82,t);
  p.gx=keys(t,{50,.724,56,.62,57,.54,57.31,.71,58.46,.713,58.73,-.681,59.52,-.71,59.796,.125,60.33,.04,60.49,.716,65,.716,65.48,-.22,66,.227,67,.549,81,.616,89,.658,89.56,-.23,90.61,.66});
  p.gy=.23-.48*W(58.44,58.97,60.44,60.94,t);
  p.worry=.933;p.oh=.68*W(57.92,58.47,60.32,60.97,t)+.53*g(81.18,.312,t);
  p.squint=.27*W(65.29,65.87,67.63,68.38,t);
 }
 if(t>=100){
  p.gy=.341;p.gx=.512;
  float rest=W(103.52,104.54,106.14,107.31,t);
  p.shut=sat(p.shut+rest);p.rot-=.191*rest;p.lift[1]+=.297*rest;p.swing[1]-=.27*rest;
  p.dy+=.067*rest-.038*g(105.551,.281,t);p.shell-=.103*rest;p.smile=.988;
 }
 for(float k:replies){
  float d=t-k;
  if(d<-.748||d>.654)continue;
  p.tap=fmax(p.tap,W(-.708,-.216,.123,.606,d));
  p.knock+=g(0,.064,d);
  p.rot+=.077*g(-.048,.112,d)-.089*g(.116,.089,d);
  p.dy+=-.075*g(0,.081,d)+.113*g(.142,.142,d);
  p.gx-=.533*W(-.39,-.243,.002,.178,d);
  p.lift[1]+=.183*g(.1,.19,d);
 }
 p.gx-=.29*p.tap;
 // The little player tries to match the careful step.
 if(t<54.&&t>49.5){
  float tryit=W(50.08,50.728,51.269,51.742,t);
  p.raise[1]+=.417*tryit;p.lift[1]+=.284*tryit;p.rot+=.141*tryit;
  p.dy+=.127*tryit-.11*g(51.757,.114,t);p.gy-=.641*W(50.2,50.56,51.14,51.382,t);
  p.oh+=.394*W(51.468,51.711,51.844,52.01,t);
  p.lift[1]+=.396*W(52.609,53.038,53.299,53.818,t);
  p.swing[1]+=.54*W(52.602,53.161,53.317,53.79,t);
  p.squint+=.272*S(52.291,53.171,t);
  p.eye-=.103*S(52.243,53.299,t);
 }
 if(t>54&&t<83){
  float call=W(65.352,66.219,67.201,67.871,t);
  p.rot-=.143*W(58.117,58.672,59.173,59.857,t);
  p.lift[1]+=.33*W(58.367,59.163,59.67,60.881,t);
  p.lift[0]-=.249*W(59.66,60.447,65.519,66.2,t);
  p.lift[1]+=.146*call;
  p.dy+=.117*call;
  p.eye+=.073*call;
  p.ant+=.141*call-.054*W(59.123,60.312,65.12,66.2,t);
 }

 if(t>88.9&&t<111.4){
  float fear=W(89.034,89.426,90.711,91.229,t);
  p.gy+=.336*fear;p.dy-=.078*fear;
  p.lift[1]+=.136*fear;p.ant-=.131*fear;
  float happy=W(103.44,104.632,106.455,107.64,t);
  p.lift[0]-=.194*happy;
  p.lift[1]+=.063*happy;p.reach[1]+=.13*happy;
  p.lift[1]+=.358*W(102.119,102.581,103.754,104.385,t);
  p.reach[1]+=.213*W(102.312,103.11,103.971,104.518,t);
  p.rot+=.18*g(103.818,.189,t);
  p.dy-=.136*g(103.931,.102,t);
  p.swing[0]+=.51*happy;
  p.squint+=.317*happy;
  p.gx-=.346*W(108.63,109.391,110.166,110.814,t);
 }
 p.open[0]=.133;
 if(t>90.431&&t<99.5){
   float miss=W(90.63,90.921,97.224,97.51,t);
   float panic=W(90.672,91.137,96.876,97.611,t);
   p.open[0]+=.442*miss;p.gx-=1.297*panic;p.gy-=1.003*panic;
   p.oh+=.956*W(90.77,91.22,96.616,97.182,t);
   p.lift[1]+=.337*panic;
   p.swing[1]+=.472*panic;
   p.reach[0]+=.127*miss;
   p.dy-=.174*W(96.53,97.305,97.56,98.067,t);
   p.rot+=.171*W(96.62,97.218,97.455,97.992,t);
   p.shut+=g(97.407,.078,t);
   p.smile+=.781*W(97.814,98.427,98.994,99.4,t);
 }
 p.shell+=.065*p.knock-.047*p.tap;
 p.turn-=.086*p.tap;
 p.lift[1]+=.071*sinf(3.16*t)*p.tap;
 return p;
}
Pose herd(int j,float t){
 Pose p;p.id=2+j;p.scale=j==1?.76:.824;p.x=5.649+3.71*j+.982*(1-S(0,4,t));p.z=-.61-.24*j;
 travel(p,t,1.41+j*.281,9.206+j*.215,5.63+j*.36);
 travel(p,t,12.816-.21*j,23.73-.23*j,6.6);
 travel(p,t,32.1-j*.45,41.71,6.462);
 travel(p,t,56.37,61.87,2.28);
 float stop=W(9.23+j*.49,9.81+j*.49,12.17,12.62,t)+W(56,56.71,77,78,t);
 p.turn=-.323*stop;p.gx=.64-1.49*stop;p.gy=-.08+.175*stop;
 p.squint=.12+stop*(j?.57:.19);p.smile=.2-stop*(j?.76:.54);
 p.shut=blinks(t,{9.48f+j*.48f,11.41f+j*.25f,12.61f,56.41f,58.23f});
 if(t>82.){
  float see=S(93.+j*.144,95.241+j*.311,t);
  p.gx-=1.437*see;
  p.shut=blinks(t,{86.741f+j*.29f,93.379f+j*.361f,117.39f+j*.262f,119.527f+j*.068f});
  p.smile+=.71*see;
  float beat=sin((t-116.718-j*.121)*tau*.75f);
  p.lift[j%2]+=see*(.231+.159*beat);
  p.dy-=.108*see*beat;
  p.rot+=.127*see*beat;
  p.shell-=.061*see*beat;
 }
 float old=W(9.87,10.385,11.973,12.468,t);
 if(j==0){
  p.side[0]-=.349*old;p.lift[0]+=.251*old;p.swing[0]-=.417*old;
  p.open[0]=.196-.17*old;p.rot+=.131*old;
  p.squint+=.317*old;
 }
 if(j==1){p.dy-=.163*old;p.squint+=.246*old;p.gy-=.17*old;}
 if(j==2){p.oh=.49*old;p.eye+=.089*old;}
 p.dy+=.034*sinf(t*4.38+j);return p;
}
