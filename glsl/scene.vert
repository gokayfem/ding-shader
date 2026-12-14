vec3 cubic(vec3 a,vec3 b,vec3 c,vec3 d,float t){return mix(mix(mix(a,b,t),mix(b,c,t),t),mix(mix(b,c,t),mix(c,d,t),t),t);}
float cubic(float a,float b,float c,float d,float t){float u=1.-t;return u*u*(u*a+3.*t*b)+t*t*(3.*u*c+t*d);}
vec2 swell(vec2 z){
 float t=f.weather.x;
 float w=z.y-f.water.z-.44*sin(z.x*.648-t*1.03);
 float drift=sin(z.x*.593+1.842)+.418*sin(z.x*1.201-1.29*t);
 w-=f.water.w*(.741*drift+.187*sin(z.x*3.921-t*2.56));
 float tide=ramp(f.water.y+.21,f.water.y-1.1,z.y);
 float crest=exp(-.716*sq((w+1.1)*(w<(-1.1)?.516:1.06)));
 float foam=.13*sin(8.24*z.x+t*2.3)*sin(3.99*z.y-7.81*t)+.1*sin(z.y*7.3-5.*t+.82*sin(z.x*2.31));
 float sea=ramp(-5.,-20.3,z.y)*(.836+.551*sin(.793*z.y-t*1.48+sin(z.x*.411))+.23*sin(1.22*z.y-t*1.784+.41*sin(z.x*.81)));
 float base=-.016+tide*(.084+.052*f.weather.w+.038*sin(z.y*3.4+z.x*.88-2.2*t)+sea+sea*.299*foam);
 float wave=f.water.w;
 float roll=ramp(86.37,89.115,t+.916*sin(z.x*.392)+.23*sin(z.x*1.23));
 wave*=1.-roll*.47;
 float lift=crest*(.61+wave*(3.788+.487*sin(z.x*.527+.98*t)+.168*sin(2.1*z.x-t*1.3)))*(1.+foam*.246);
 float curl=wave*(1.367*exp(-sq((w+1.12)*1.21))-.57*exp(-sq((w-.19)*.891)));
 lift+=roll*wave*.65*exp(-sq(.921*(w-.891)));
 float lip=exp(-sq((w+1.13)*2.31));
 float breaker=wave*roll;
 lift+=wave*crest*(.591*drift+.334*foam+.183*sin(z.x*5.14-t*4.6));
 float edge=sin(z.x*3.51+t*3.74)+.31*sin(z.x*7.661-t*4.82);
 curl+=wave*(.32+.19*edge)*lip+breaker*(1.239+.247*edge)*exp(-sq((w+1.344)*1.723));
 lift-=breaker*(1.411+edge*.651)*lip;
 float advance=roll*wave*.934;
 return vec2(base+lift,z.y+curl+advance);
}
vec3 position(Part m,vec2 uv){
 float t=uv.y,phi=tau*uv.x,s=sin(phi),c=cos(phi);
 vec4 a=m.a,b=m.b,d=m.d;int shape=int(m.info.x);
 switch(shape){
  case 1:{
   vec3 p=cubic(a.xyz,b.xyz,m.c.xyz,d.xyz,t);
   vec3 dir=normalize(mix(mix(b.xyz-a.xyz,m.c.xyz-b.xyz,t),mix(m.c.xyz-b.xyz,d.xyz-m.c.xyz,t),t));
   vec3 x=normalize(cross(dir,abs(dir.z)>.958?worldY:vec3(0.,0.,1.)));
   return p+(x*s+cross(x,dir)*c)*cubic(a.w,b.w,m.c.w,d.w,t);
  }
  case 2:{float r=a.x+a.y*cos(t*tau);return vec3(r*s,a.y*sin(t*tau),r*c);}
  case 3:{
   float h=t*1.57078, r=1.266*cos(h),y=1.265*sin(h);
   vec3 p=vec3(s*r,y,c*r);
   vec3 u=p-vec3(-.807,.682,.697);u.x+=.38*u.y;u.y-=.39*u.z;
   float dist=dot(u,u*vec3(1.2,1.62,.84));
   return p*(1.-.119*exp(-13.*dist)+.017*exp(-3.*sq((dist-.19)*8.)));
  }
  case 4:{
   float u=(uv.x-.5)*pi*1.01,ang=a.z>0.?a.x+(t-.65)*.121*a.y:mix(a.x,2.65*a.y,t);
   if(a.z>1.5)ang=a.x+(.069+t*.161)*a.y;
   return vec3(sin(u),cos(u)*sin(ang),cos(u)*cos(ang))*(a.z>1.5?1.03+.032*sin(pi*t):a.z>0.?1.045:1.028);
  }
  case 5:{
   float t0=uv.x*2.27;
   float h=4.14-t0*tau;
   float r=.966*exp(-t0*1.122);
   float thick=r*(.785+.021*sin(tau*uv.x*61.))*(.91+.09*cos(t*tau*3.));
   vec3 axis=vec3(cos(h),sin(h),0.);
   return axis*(r-.19*thick+thick*cos(t*tau))+vec3(0.,.129,.51*t0+.976*thick*sin(t*tau));
  }
  case 7:{
   float r=(.158+.023*t)*ramp(0.,.076,min(t,1.-t));
   return vec3(r*s,r*c,(t-.5)*.493);
  }
  case 8:{
   float h=(t-.5)*3.14152;vec3 p=vec3(cos(h)*s,sin(h),cos(h)*c);p=sign(p)*pow(abs(p),vec3(.51,.371,.615));
   float k=(.5+.5*sin(p.y*8.+p.x*1.49))+.36*sin(19.*p.y+3.*p.z+a.y);
   p.xz*=1.+a.x*(.713*sin(p.z*3.2+p.x*3.71+a.y)+k*.461+.19*cos(7.*p.x+5.*p.z));
   p.y+=a.x*(.417*sin(3.76*p.x+a.y+2.1*p.z)+.279*cos(8.*p.z+p.x));
   return p;
  }
  case 9:{
   float a0=t*3.56-.21;float x=cos(a0),y=sin(a0);
   float broad=1.84+.42*sin(a0*5.)+.241*sin(a0*13.)+.814*abs(x);
   float r=broad*sign(s)*pow(abs(s),.639);
   vec3 p=vec3((6.74+r)*x,(5.991+.866*r)*y,2.28*sign(c)*pow(abs(c),.614));
   p.y+=.21*cos(p.x*1.246+p.z*.721)+.036*sin(7.*p.x+p.z*9.);
   p+=vec3(x,y,c)*(.14*sin(3.63*p.y+2.21*p.x+1.36*p.z)+.112*cos(4.*p.y-1.74*p.x+.664*p.z));
   return p;
  }
  case 14:{
    float x=uv.x*2.-1.,h=sin(2.676*t)*a.y;
    float twist=a.w*5.151+2.87*t+a.z*t*3.3;
    float w=x*a.x*pow(max(.0,sin(3.131*t)),.55);
    return vec3(w*cos(twist)+t*t*a.z,h+.17*t-w*w*3.,w*sin(twist)+.93*t*t);
  }
  case 15:{
   float u=phi*.351-1.11;
   float r=t*(1.+.036*sin(phi*8.));return vec3(sin(u)*r,.049+.249*sin(2.234*t)*cos(u)+.052*t*sin(phi*8.),cos(u)*r-.422);
  }
  case 11:{
    float l=phi*37.+a.x;
    float r=1.276+.021*cos(l)+.025*cos(t*tau);
    return vec3(r*s,.045+.022*sin(l)+.025*sin(t*tau),r*c);
  }
  case 12:
  case 13:{
   float x=uv.x*2.-1.;
   float edge=sqrt(max(0.,1.-x*x));
   float yy=a.y+.107*a.z*x*x+.015*x*(1.-a.w);
   float radius=(.012+.087*a.w)*edge;
   float y=yy+radius*(2.*t-1.);
   if(shape==13)y=yy+radius*b.x+(.013+.008*a.w)*cos(tau*t)*edge;
   float z=.537*sqrt(max(.01,1.-sq(a.x*x/.847)-sq(y/.509)));
   z+=shape==13?.009+.012*edge*sin(tau*t):.009;
   return vec3(a.x*x,y,z);
  }
  case 6:{vec2 z=(uv-.5)*vec2(62.,39.);
    z+=vec2(12.5,-5.);
    if(z.y<-13.)z.y-=sq(13.+z.y)*1.062;
    if(abs(z.x-12.5)>24.)z.x+=sign(z.x-12.5)*sq(abs(z.x-12.5)-24.)*1.94;
    return vec3(z.x,swell(z));}
  default:{
   float h=(t-.5)*3.14158;vec3 p=vec3(cos(h)*s,sin(h),cos(h)*c);
   if(int(m.info.y)==6){p=p*(1.+a.x*(sin(p.x*3.1+4.*p.y)*cos(p.z*5.)+.35*sin(9.*p.z+6.*p.x)));p.y+=.074*sin(5.*p.x);}
   else if(int(m.info.y)==1){p.x*=1.+a.x*p.y;p.y+=a.y*p.x*p.x;}
   return p;
  }
 }
}
vec2 shadowUV(vec3 p){vec3 d=p-f.center.xyz;return vec2(dot(d,f.sx.xyz),dot(d,f.sy.xyz))/f.center.w;}
float shadowZ(vec3 p){return .5-dot(p-f.center.xyz,f.light.xyz)/96.;}
vec4 project(vec3 p){vec3 d=p-f.eye.xyz;float w=dot(d,f.fw.xyz);return vec4(dot(d,f.rt.xyz)/f.rt.w,dot(d,f.up.xyz)*1.7777778/f.rt.w,w*1.0001-.12,w);}
vec3 wp(Part m,vec3 p){return m.O.xyz+m.X.xyz*p.x+m.Y.xyz*p.y+m.Z.xyz*p.z;}
out vec2 meshUV;
out vec3 worldPos,objectPos,normalDir;
flat out vec4 material,ink,param;

uniform sampler2D objects;
uniform int base;
layout(location=0) in vec2 grid;
vec4 record(int k){return texelFetch(objects,ivec2(k&1023,k>>10),0);}
void main(){
 int i=10*(gl_InstanceID+base);
 Part m=Part(record(i),record(i+1),record(i+2),record(i+3),record(i+4),record(i+5),record(i+6),record(i+7),record(i+8),record(i+9));
 param=m.a;ink=m.ink;material=m.info;
 meshUV=grid;objectPos=position(m,grid);
 vec3 w=wp(m,objectPos);
 worldPos=w;
 if(pass==1){
   gl_Position=vec4(shadowUV(w),shadowZ(w),1.);
 }else{
   vec2 dx=vec2(.00068,0.);
   vec3 a=position(m,grid+dx)-position(m,grid-dx);
   vec3 b=position(m,grid+dx.yx)-position(m,grid-dx.yx);
   mat3 space=mat3(m.X.xyz,m.Y.xyz,m.Z.xyz);
   normalDir=normalize(cross(space*a,space*b)+1.e-19*worldY);
   if(pass==2)w.y=-w.y;
   gl_Position=project(w);
   gl_Position.xy+=vec2(f.sx.w,f.sy.w)*gl_Position.w/f.opt.xy;
 }
 gl_Position.y=-gl_Position.y;
 gl_Position.z=gl_Position.z*2.-gl_Position.w;
}
