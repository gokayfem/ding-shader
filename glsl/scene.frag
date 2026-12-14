vec3 env(vec3 d,sampler2D n,float rough){
 float y=d.y+.009;vec2 p=d.xz/(abs(y)+.13);float rock=F(n,p*1.18);
 vec3 envColor=mix(vec3(.39,.188,.069),vec3(.97,.646,.336),rock);
 envColor=mix(envColor,vec3(.046,.079,.087),ramp(-.41,-.24,y-.19*rock)*ramp(.116,-.074,y-.245*rock));
 envColor=mix(envColor,mix(vec3(1.536,1.89,2.47),vec3(.168,.448,.952),sat(y*1.63))+rock*.46,ramp(.0,.072+rough*.56,y-.22*rock));
 float s=sat(dot(f.light.xyz,d));
 return envColor+vec3(1.,.669,.278)*(pow(s,24.)*1.85+10.*pow(s,154.));
}
float shade(vec3 p,vec3 nl,sampler2DShadow sh,float seed){
 vec2 xy=shadowUV(p)*vec2(.5,-.5)+.5;
 if(any(greaterThan(abs(xy-.5),vec2(.499))))return 1.;

 float dz=.0027*f.center.w;
 float z=shadowZ(p+nl*(dz*.47))-dz*.0048;
 float v=0.;vec2 r=vec2(cos(seed*tau),sin(seed*tau));
 for(int j=0;j<9;j++){
  v+=texture(sh,vec3(xy+r*(.00043*sqrt(float(j))),z));
  r=vec2(-.737*r.x-.676*r.y,.676*r.x-.737*r.y);
 }
 return v/9.;
}
vec3 schlick(vec3 c,float ndv){return c+(1.-c)*pow(sat(1.-ndv),5.);}
float spec(vec3 n,vec3 h,float a){
 float den=1.+sq(sat(dot(n,h)))*(sq(a)-1.);
 return sq(a/den)*.23;
}
vec3 fog(vec3 c,vec3 w,vec3 d,float dist,sampler2D noise){
 float t=f.weather.x;
 float rem=max(0.,dist-f.eye.w-.824);
 float a=rem*.0174;
 vec3 haze=mix(vec3(.267,.543,.638),vec3(1.24,.532,.183),f.weather.z);
 float mu=pow(sat(dot(d,f.light.xyz)),4.);
 haze+=vec3(1.381,.643,.158)*mu;
 float distanceGlow=ramp(1.,23.,rem);
 haze+=vec3(1.69,.923,.412)*ramp(.74,1.,dot(d,f.light.xyz))*(.517+.41*f.weather.z);
 float air=ramp(-.163,.079,d.y);
 haze+=vec3(.637,.346,.052)*air*distanceGlow*.46;
 if(f.weather.y<.99){
  float rays=(.644+.433*N(noise,vec2(d.x*17.+.061*t-d.y*6.1,d.y*1.14)));
  c+=vec3(1.648,.993,.419)*(.083+.342*distanceGlow)*rays*pow(sat(dot(d,f.light.xyz)+.134),5.)*(1.-f.weather.y);
 }
 if(f.weather.y>.0001){
   float mask=f.weather.y;
   float air=max(.0,dist-f.eye.w-.24);
   float depth=min(13.,air);
   vec2 move=vec2(t*.411,t*.168);
   float clouds=0.;
   for(int j=0;j<4;j++){
    vec3 u=w-d*depth*(float(j)+.51)*.25;
    vec2 s=u.xz*vec2(.478,.367)-move+u.y*vec2(.162,.55);
    clouds+=F(noise,s)*.25;
   }
   float density=.147+.491*ramp(.213,.861,clouds);
   float wide=(f.fw.w==15.||f.fw.w==23.)?.35:1.;
   float lost=(f.fw.w==26.&&f.weather.x<96.332)?ramp(f.hero.x-1.75,f.hero.x-3.85,w.x):0.;
   float whiten=mask*(depth*density*wide+.029+lost*5.7);
   if(f.fw.w==16.)whiten+=.91*exp(-sq((t-59.516)*1.253))*ramp(.9,.18,w.y);
   if(f.fw.w==15.)whiten+=mask*1.35*ramp(16.,4.3,w.x)*ramp(1.9,.41,w.y);
   if(f.fw.w==17.)whiten+=ramp(5.56+.271*sin(t*4.46+w.z*3.5),2.72,w.x)*2.48;
   if(f.fw.w==23.){
     whiten*=.595;
     whiten+=1.534*ramp(13.41,26.36,air)+1.094*ramp(11.,19.,air)*ramp(1.,6.,w.y);
     float veil=ramp(-1.2,-4.1,w.z)*(1.-ramp(3.6,9.2,w.y));
     whiten+=veil*.61*ramp(.362,.641,clouds)*ramp(.481,.923,f.water.w)*ramp(87.169,88.344,t);
   }
   if(f.fw.w>=16.&&f.fw.w<=28.){
    float scud=ramp(18.,72.,dist);
    whiten+=.96*scud;
   }
   if(f.fw.w==27.)whiten+=2.11*ramp(f.hero.x-1.72,f.hero.x-3.51,w.x)*ramp(101.654,99.76,t);
   a+=whiten;
   float low=1.-ramp(.0,2.65,w.y);
   vec3 morning=mix(vec3(.089,.173,.263),vec3(.533,.792,.927),ramp(.239,.747,clouds));
   morning+=vec3(.107,.145,.153)*(1.-low+mu);
   morning=mix(morning,vec3(.241,.457,.663)+vec3(.091,.134,.122)*sat(d.y+.4),ramp(15.,24.,dist)*.917);
   if(f.fw.w==23.){
     float skyband=ramp(.019,.267,d.y+.147);
     morning*=mix(vec3(1.),vec3(.53,.659,.754),ramp(1.,5.,w.y));
     vec2 bank=d.xy*vec2(3.16,8.67)+vec2(.073*t,.013*t);
     float v=F(noise,bank+F(noise,bank*2.06)*.711);
     vec3 skyFog=vec3(.368,.567,.706)*(.996-.483*skyband)*(.731+.571*v);
     morning=mix(morning,skyFog,ramp(6.8,24.41,air));
     a+=1.77*ramp(8.1,21.3,air);
   }
   haze=mix(haze,morning,mask);
 }
 return mix(c,haze,1.-exp(-a));
}
float track(vec2 z,vec4 who,sampler2D noise){
 vec2 p=(z-who.xy*vec2(0.,1.))/who.z;
 float row=abs(p.y-.065*sin(p.x*.821)-.063*sin(p.x*1.956))-.711;
 if(who.z<.8)p.x*=.931;
 p.x+=row*.33+.06*N(noise,z*2.36);
 float x=(fract(p.x*1.556+.5+.086*sin(p.x*1.712))-.5)*6.2;
 float y=row*5.891;
 return (sq(x)+sq(y)+.268*N(noise,z*37.))+(1.-ramp(.0,.273,(who.w-z.x)/who.z))*8.;
}
in vec2 meshUV;
in vec3 worldPos,objectPos,normalDir;
flat in vec4 material,ink,param;

uniform sampler2DShadow sh;
uniform sampler2D noise,refl;
layout(location=0) out vec4 colour;
layout(location=1) out vec4 info;
void main(){
 int mat=int(material.y);vec3 p=worldPos,local=objectPos;
 vec3 eye=f.eye.xyz;if(pass==2)eye.y=-eye.y;
 vec3 view=normalize(eye-p),l=f.light.xyz,h=normalize(l+view),n=normalize(normalDir);
 if(dot(n,view)<0.)n=-n;
 vec2 uv=meshUV;float aseed=hash(gl_FragCoord.xy+f.opt.w);
 float shadow=shade(p,n,sh,aseed);
 vec3 al=ink.xyz,col=vec3(0.),ref=vec3(.034);float rough=.39,metal=0.,sss=0.,occ=1.;
 vec2 detail=vec2(local.x+.64*local.z,local.y-.32*local.z);
 float micro=0.;float ndv=sat(dot(n,view));
 if(mat==2){
  vec3 gaze=param.xyz;
  vec3 x=normalize(cross(worldY,gaze)),y=cross(gaze,x);
  vec2 iris=vec2(dot(n,x),dot(n,y))-.073*vec2(dot(view,x),dot(view,y));
  float r=length(iris),theta=atan(iris.y,iris.x);
  float axis=r+.008*sin(theta*18.);
  float fibres=N(noise,vec2(theta*39.,axis*9.))*.44+N(noise,vec2(theta*109.,r*17.))*.56;
  float hole=.482+ink.w;
  float rim=ramp(hole-.019,hole+.024,r)*ramp(.701,.605,r);
  vec3 ic=mix(vec3(.005,.009,.019),mix(vec3(.037,.478,.487),vec3(.987,.329,.028),param.w==1.?1.:0.)*(.019+2.286*fibres*fibres)*(.731-1.013*iris.y),rim);
  ic+=vec3(.527,.395,.066)*ramp(.045,.007,abs(r-hole-.032)+.01*sin(theta*74.))*fibres*sat(.58-.92*iris.y);
  al=mix(ic,al,ramp(.705,.738,r));
  vec3 rr=reflect(-view,n);
  vec3 glint=normalize(view+vec3(-.62,.711,.085));
  float hl=ramp(.959,.987,dot(rr,glint));
  float hl2=ramp(.993,.999,dot(rr,normalize(view+vec3(.623,-.34,0.))));
  vec3 cn=env(rr,noise,.1);
  col=cn*(.019+.092*pow(1.-ndv,3.))+vec3(4.06,3.21,2.16)*hl+vec3(.94,1.21,1.46)*hl2;
  col+=vec3(.037,.072,.106)*ramp(.102,.461,iris.y)*ramp(.824,.431,r);
  col+=vec3(1.813,2.879,3.1)*ramp(.99842,.9996,dot(rr,normalize(view+vec3(-.28,.639,.03))));
  col+=vec3(.152,.334,.384)*pow(sat(dot(rr,normalize(view+vec3(.367,-.329,-.1)))),16.)*ramp(.403,.566,r);
  al*=.551+.449*sat(1.-local.y*1.87);
  rough=.123;ref=vec3(.018);
  occ=.75+.25*ramp(.69,.3,local.y);
 }else if(mat==3){
  vec2 pp=detail*11.;
  float field=F(noise,pp*.317)*.67+.33*F(noise,pp*2.31);
  float dirt=ramp(.576,.744,field);
  vec4 grit=ns(noise,pp*26.);
  float lines=ns(noise,vec2(uv.x*36.,local.y*297.)).g;
  al=mix(al*(.876+.169*grit.x+.096*lines),vec3(.043,.126,.101),dirt*.84);
  n=normalize(n+(.031+.092*dirt)*(grit.yzw-.5)+worldY*(lines-.5)*.026);
  metal=.958-.249*dirt;ref=al;
  rough=.208+.166*dirt+.1*grit.w;
  vec3 rr=reflect(-view,n);
  col=schlick(al,ndv)*env(rr,noise,rough)*(.574-.35*dirt);
  if(int(material.x)==3){
   vec2 h=vec2(uv.x*tau,local.y);
   float line=abs(h.y-.31-.071*cos(h.x*19.));
   float line2=abs(h.y-.31+.071*cos(h.x*19.));
   float dots=length(vec2(fract(h.x*38./tau+.5)-.5,(h.y-.31)*4.7));
   float engrave=min(min(line,line2),abs(dots-.117)*.174);
   float dark=ramp(.008,.001,engrave);
   col*=1.-dark*.713;
   col+=vec3(.31,.154,.043)*ramp(.003,.0,abs(engrave-.009));
   vec2 scratch=vec2(uv.x*47.,h.y*79.);
   float etch=ramp(.919,.986,N(noise,scratch*vec2(.7,3.)+.1*field));
   col+=vec3(.344,.211,.072)*etch;
   col*=1.-.63*ramp(.221,.184,h.y);
  }
 }else if(mat==7){
  vec2 z=p.xz;
  float a=F(noise,z*.618);float sand=F(noise,z*7.4);
  vec4 k=ns(noise,z*126.);
  float grit=dot(k.xy,vec2(.636,.364));
  float crystals=N(noise,z*72.);
  float shellchips=ramp(.714,.959,crystals)*(f.fw.w==17.?.387:1.);
  grit*=.714+.581*crystals;
  float time=f.weather.x;
  vec2 ch=z-vec2(.52,.96)*time;
  float front=z.y-f.water.y+.216*sin(z.x*1.31+time)+.534*(a-.5);
  float surf=ramp(.36,-.07,front);
  float ht=a*.159-.082+.027*(sand-.5);
  float wave=f.water.x+.019*sin(z.x*.9+z.y*1.7+time*1.5)+.127*surf;
  float wet=ramp(.107,-.031,ht-wave),pool=ramp(.012,-.004,ht-wave);
  float edgeSheet=ramp(.022,.0,abs(ht-wave));
  float foam=.0;
  vec4 kidTrack=f.baby;
  if(f.fw.w==17.){kidTrack.y=1.83;kidTrack.z=.588;kidTrack.w=6.9;}
  float trail=min(track(z,f.hero,noise),track(z,kidTrack,noise));
  float digging=ramp(1.06,.37,trail);
  float rim=ramp(.54,.03,abs(trail-1.196));
  float contact=0.;
  for(int j=0;j<12;j++){
   vec4 ft=f.feet[j];
   vec2 dd=(ft.xz-z)/ft.w;
   contact+=exp(-64.*dot(dd,dd)-24.*max(.0,ft.y/ft.w));
  }
  al=mix(vec3(.523,.299,.131),vec3(.184,.093,.039),wet)*(.232+sand*.466+grit*.971);
  al*=1.-.69*digging+.482*rim;
  al*=.948+.154*F(noise,z*vec2(1.66,7.91)+.39*sin(z.x*1.18));
  al=mix(al,vec3(.81,.551,.346),shellchips*.589);
  al*=1.-.209*edgeSheet;
  al=mix(al,vec3(.021,.112,.133),ramp(.24,-2.,front));
  al*=1.-.76*sat(contact);
  float penumbra=exp(-.87*dot(z-f.hero.xy,z-f.hero.xy))+.86*exp(-3.86*dot(z-f.baby.xy,z-f.baby.xy));
  occ*=1.-.514*sat(penumbra);
  vec3 face=n;
  n=normalize(vec3((k.y-.5)*.72,1.,(k.z-.5)*.72));
  float shallow=F(noise,ch*vec2(1.1,3.272)+time*.51);
  vec3 nw=normalize(face+vec3(.136*(F(noise,ch*vec2(3.1,7.)+time*.49)-.5),0.,.239*(shallow-.5)));
  nw=normalize(nw+(k.yzw-.5)*.136*ramp(.017,.0,abs(ht-wave)));
  n=normalize(mix(n,nw,pool+.254*(1.-pool)*wet));
  vec3 rr=reflect(-view,n);
  vec3 mir=readLight(texture(refl,gl_FragCoord.xy/f.opt.xy+n.xz*vec2(.151,.311)).rgb);
  float fred=.048+.849*pow(1.-sat(dot(view,n)),3.3);
  float kref=fred*max(wet*.252,pool);
  if(f.weather.w>.061&&surf>0.){
   for(int j=0;j<12;j++){
    vec3 at=f.feet[j].xyz;
    vec2 d=at.xz-z;
    float r=length(d);
    float ring=sin(r*51.-time*17.+float(j)*4.)*exp(-r*4.7)*ramp(.04,.112,r)*surf;
    n.xz+=d*.342*ring*f.weather.w;
   }
   n=normalize(n);
  }
  vec3 envr=mix(mir,sky(rr,noise),ramp(.13,.43,length(n.xz)));
  col+=mix(env(rr,noise,.2),envr,pool)*kref;
  vec2 sparkleDir=normalize(vec2(-.39,1.));
  float dSun=sat(dot(rr,l));
  float shine=pow(sat(dot(rr,normalize(vec3(-.178,.291,-1.)))),18.);
  float flash=ramp(.72,.939,N(noise,ch*vec2(4.34,14.14)+.51*time));
  col+=vec3(1.37,.88,.429)*(1.-f.weather.y)*(sparkleDir.y*14.7*flash*shine*pool+12.*pow(dSun,72.)*kref);
  col+=vec3(1.,.748,.33)*2.69*edgeSheet*sat(.11+shine)*shellchips*(1.-f.weather.y);
  col+=vec3(.48,.81,.871)*.149*pool*shallow;
  al*=1.-kref;ref=vec3(.016+.044*grit);rough=mix(.321,.09,pool);
  if(front<.536){
   float fields=F(noise,ch*2.66+shallow*2.34);
   float sunlit=pow(sat(dot(rr,normalize(vec3(-.186,.19,-1.)))),11.);
   vec3 flux=vec3(.024,.22,.29)*(.526+.736*shallow);
   col=mix(col,flux+col*.392,ramp(-.38,-2.1,front)*(.916-.619*f.weather.y));
   col+=vec3(1.46,1.21,.861)*sat(shallow-.28)*sunlit*flash*13.*(1.-f.weather.y);
   float edge=ramp(86.971,89.415,time+.46*sin(z.x*.392)+.11*sin(z.x*1.23));
   float crest=ramp(2.79,4.27,p.y+f.water.w*edge*(1.61+fields*1.42));
   float froth=ramp(.641,.839,fields+.073*grit+.227*crest);
   float foamLine=ramp(.92,.0,p.y)*ramp(-2.6,-1.37,front)*f.water.w;
   froth+=foamLine*.49;
   float wetFoam=ramp(.475,.791,fields*.561+.749*shallow+.171*grit);
   froth+=edge*wetFoam*surf*.621*ramp(97.,91.,time);
   froth+=f.water.w*.218*N(noise,vec2(z.x*.695+1.45*shallow,p.y*1.85+time*1.55));
   foam=surf*sat(froth+ramp(.32,.042,abs(front+.041-.237*fields))*.713+crest*.481);
   n=normalize(n+(k.rgb-.5)*foam*.534);
   al=mix(al,vec3(.694,.892,.918),foam);
   col=mix(col,vec3(.082,.298,.397)*(.319+fields),foam);
   float crestFace=f.water.w*ramp(.35,1.723,p.y);
   al=mix(al,mix(vec3(.016,.057,.093),vec3(.918,.989,1.17),foam),crestFace);
   col=mix(col,mix(vec3(.014,.108,.161)*(.038+fields),vec3(.628,.774,.861),foam),crestFace);
   if(f.water.w>.0002){
    vec2 flow=vec2(z.x+.389*p.y,p.y+.156*z.y+time*1.241);
    float turbulent=F(noise,flow*1.741+.758*fields);
    float foamveins=F(noise,flow*vec2(4.91,2.74)+.933*turbulent);
    float film=ramp(.731,.963,.974-.56*abs(.49-foamveins)*3.86);
    float lace=film*ramp(.36,.594,turbulent);
    float aerated=surf*sat(ramp(.266,.897,p.y)*f.water.w);
    float angle=1.-ramp(.14,.98,face.y);
    float bluegreen=ramp(.64,3.441,p.y);
    float teals=sat(bluegreen+.323*(turbulent-.5)+.259*(fields-.5));
    float white=sat(foam*.856+lace*.393+.316*ramp(.428,.664,foamveins)*edge);
    white=sat(white+.711*ramp(2.9,4.21,p.y+edge*1.911+turbulent*.68));
    vec3 water=mix(vec3(.002,.038,.102),vec3(.122,.876,.752),teals*teals);
    water*=(.351+fields*.492+.251*foamveins)*(1.-.569*angle);
    vec3 milk=vec3(.81,.981,1.09)*(.397+.347*foamveins+.257*shallow);
    al=mix(al,mix(vec3(.011,.059,.134),milk,white),aerated);
    col=mix(col,mix(water,milk*.891,white*white),aerated);
    col+=vec3(.341,.886,.873)*sat(teals)*max(0.,face.y)*aerated*.61;
    float line=ramp(.114,.0,abs(front+.12-.387*(fields-.493)));
    col+=vec3(.512,.678,.712)*(.261+foamveins)*f.water.w*line;
   }
   rough+=.311*foam;
  }
 }else if(mat==12){
  al*=.31;
  col=vec3(.031,.071,.078)+.061*env(reflect(-view,n),noise,.13)+pow(1.-ndv,2.)*vec3(.16,.34,.49);
  col+=vec3(2.6)*ramp(.91,.992,dot(n,normalize(view+vec3(-.73,.99,.11))));
  rough=.091;
 }else if(mat==11){col=vec3(1.23,1.62,1.72);
 }else if(mat==8){
  float ridge=sin(uv.x*tau*61.);
  float stripe=sin(uv.x*141.+.739*sin(uv.y*25.13)+sin(uv.y*38.+uv.x*55.));
  float bands=ramp(.14,.773,stripe);
  al=mix(al,vec3(.998,.736,.419),bands*.75);
  al*=.847+.239*ridge+.191*N(noise,detail*124.);
  rough=.276;col=env(reflect(-view,n),noise,.27)*.069;
 }else if(mat==9){
  float a=N(noise,vec2(uv.x*52.,uv.y*21.));
  al*=.84+.28*N(noise,uv*118.)-.71*ramp(.632,.782,a);
  al=mix(al,vec3(.519,.044,.017),.921*ramp(.04,.03,abs(uv.y-.277)));
  rough=.61;
 }else if(mat==6){
  vec2 st=vec2(p.x+p.z*.586,p.y*1.84+p.x*.221);
  float a=F(noise,st*2.84);vec4 k=ns(noise,st*42.);
  float strata=F(noise,st*vec2(.421,4.57)+a*.544);
  al*=.315+.896*strata+.247*sin(st.y*19.+a*4.);
  al+=vec3(.09,.105,.036)*ramp(.42,.651,a)*sat(n.y);
  n=normalize(n+(k.xyz-.5)*.31);al*=.41+.812*a+.35*k.w;
  rough=.296+.359*ramp(.13,1.32,p.y);
 }else if(mat==10){
   float rib=sin(uv.x*49.27+uv.y*6.);
   al*=.716+.197*rib+.237*uv.y;col+=al*sat(dot(-l,n))*.48;rough=.322;
 }else if(mat==17){
   al*=.814+.311*N(noise,detail*6.816)+.04*sin(uv.x*tau*9.);
   rough=.316;
 }else if(mat==13){
  float line=.5+.5*cos(uv.y*tau*16.+uv.x*4251.);
  al*=.637+.356*line+.163*N(noise,uv*vec2(2401.,67.));
  rough=.551;
 }else if(mat==14){
  al=mix(al,vec3(1.,.558,.269),.163*ramp(.0,.56,uv.y));rough=.251;
 }else if(mat==15){
  float tongue=ramp(.579,.05,uv.y)*ramp(.079,.34,param.w);
  al=mix(vec3(.059,.004,.009),vec3(.619,.097,.093),tongue);rough=.64;
  col=vec3(.287,.046,.059)*tongue;
 }else if(mat==16){rough=.489;
 }else if(mat==1){
  sss=.187;
  vec2 d=int(material.x)==1?vec2(uv.x*41.,uv.y*20.):detail*27.;
  vec4 k=ns(noise,d*4.);
  float a=F(noise,d*.27);
  float fleck=ramp(.737,.893,N(noise,d));
  al=mix(al,vec3(1.,.581,.254),fleck*.134+.859*ramp(.57,.962,uv.y)*(ink.w>1.5?0.:ink.w));
  al*=.644+.523*a+.144*k.w;
  if(ink.w>1.5){
   float blush=ramp(.312,.088,length(vec2(abs(local.x)-.612,local.y-.12)));
   al=mix(al,vec3(.983,.082,.039),blush*.56);
   float pale=ramp(-.276,-.908,local.y+.121*a-.063);
   al=mix(al,vec3(1.,.479,.207),pale*.941);
  }
  if(int(material.x)==1&&ink.w<.1){
   float band=ramp(.086,.017,min(uv.y,1.-uv.y));
   al*=1.-.371*band;
   al=mix(al,vec3(1.,.535,.164),.341*ramp(.033,.0,abs(uv.y-.823)));
  }
  n=normalize(n+.074*(k.xyz-.5));rough=.295+.14*a;
  col=vec3(1.,.207,.054)*.161*pow(1.-ndv,3.);
 }
 float light=sat(dot(l,n));
 vec3 soft=mix(vec3(.284,.092,.062),vec3(.298,.541,.749),sat(n.y*.55+.5));
 vec3 sun=vec3(5.914,3.648,1.697);
 vec3 key=normalize(vec3(-.71,.74,.502));
 sun*=mix(vec3(1.),vec3(1.36,.742,.487),f.weather.z)*(1.-.855*f.weather.y);
 soft=mix(soft,soft*vec3(.487,.697,.919),f.weather.y);
 col*=mix(vec3(1.),vec3(.448,.687,.918),f.weather.y*.77);
 if(mat!=2)al*=mix(vec3(1.),vec3(.717,.883,1.14),f.weather.y);
 float fill=sat(dot(n,key));
 vec3 irr=soft*.469+vec3(1.,.878,.75)*(.548*fill+.051)+vec3(.88,.362,.138)*sat(-n.y)*.163;
 irr*=mix(vec3(1.),vec3(.747,.926,1.096),f.weather.y);
 irr+=f.weather.y*sat(n.y)*vec3(.153,.262,.347);
 col+=al*(1.-metal)*(irr+sun*(light*shadow+sss*.31*(1.-light)*(.2+shadow)));
 col+=schlick(ref,sat(dot(h,view)))*min(38.,spec(n,h,rough*rough))*sun*shadow*ramp(-.05,.18,light);
 col+=schlick(ref,ndv)*(.12+.782*sat(n.y))*spec(n,normalize(view+key),.219)*.91;
 col+=vec3(.467,.767,1.)*.336*pow(1.-ndv,3.)*sat(n.y+.33);
 if(mat==1)col+=vec3(1.,.18,.023)*(.068*sat(-n.y)+.09)*ramp(.3,1.,-n.x)+vec3(1.,.498,.263)*pow(1.-ndv,3.)*sat(dot(n,l)*2.+.14)*1.84*shadow*(1.-.74*f.weather.y);
 if(mat==1||mat==2||mat==14||mat==8){
   float rim=sat(dot(n,normalize(vec3(.938,.41,-.51))));
   col+=vec3(.238,.437,.625)*rim*rim*(.076+pow(1.-ndv,2.24)*.98);
  }
 float depth=gl_FragCoord.w;
 col=fog(col*occ,p,-view,1./depth,noise);

 colour=vec4(storeLight(col),1.);
 info=storeGeometry(n,1./depth);
}
