#version 300 es
precision highp float;
precision highp int;
precision highp sampler2D;
precision highp sampler2DShadow;
layout(std140) uniform Scene {
 vec4 eye,rt,up,fw,light,sx,sy,center,weather,opt,water,hero,baby,feet[12];
} f;
uniform int pass;
struct Part { vec4 O,X,Y,Z,a,b,c,d,ink,info; };
const float pi=3.14159265,tau=6.2831853;
const vec3 worldY=vec3(0,1,0);
float sq(float x){return x*x;}
float sat(float a){return clamp(a,0.,1.);}
vec3 sat(vec3 a){return clamp(a,0.,1.);}
float ramp(float a,float b,float t){float x=sat((t-a)/(b-a));return x*x*(3.-2.*x);}
float hash(vec2 p){vec3 k=fract(p.xyx*vec3(.1031,.103,.0973));k+=dot(k,k.yzx+33.33);return fract((k.x+k.y)*k.z);}

// Encoded radiance and focus fallback for 8-bit render targets.
#ifdef PACKED_OUTPUT
vec3 storeLight(vec3 c){return sqrt(clamp(c/8.,0.,1.));}
vec3 readLight(vec3 c){return c*c*8.;}
vec4 storeGeometry(vec3 n,float d){return vec4(.5+.5*n,log2(1.+d)/10.);}
vec4 readGeometry(vec4 v){return vec4(v.xyz*2.-1.,exp2(v.w*10.)-1.);}
float storeFocus(float z){return z*8.+.5;}
float readFocus(float z){return (z-.5)*.125;}
#else
vec3 storeLight(vec3 c){return c;}
vec3 readLight(vec3 c){return c;}
vec4 storeGeometry(vec3 n,float d){return vec4(n,d);}
vec4 readGeometry(vec4 v){return v;}
float storeFocus(float z){return z;}
float readFocus(float z){return z;}
#endif
