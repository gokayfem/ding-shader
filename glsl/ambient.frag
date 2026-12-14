uniform sampler2D img,geo;
layout(location=0) out vec4 result;
vec2 spiralStep(vec2 v){return vec2(-.737*v.x-.676*v.y,.676*v.x-.737*v.y);}
void main(){
 vec2 xy=gl_FragCoord.xy;
 vec2 uv=xy/f.opt.xy;vec4 raw=readGeometry(texture(geo,uv));float z=raw.w;
 vec3 c=readLight(texture(img,uv).rgb);
 float spin=hash(vec2(xy)+f.opt.w)*tau;
 vec2 dir=vec2(cos(spin),sin(spin));
 float ao=0.;
 if(z<80.){
  float rad=clamp(.32/(z*f.rt.w),.007,.12);
  vec3 nn=vec3(dot(raw.xyz,f.rt.xyz),-dot(raw.xyz,f.up.xyz),dot(raw.xyz,f.fw.xyz));
  vec2 screen=(uv-.5)*vec2(2.,1.125)*f.rt.w;
  for(int j=0;j<10;j++){
   vec2 offset=dir*(.0011+rad*sq((float(j)+.5)/10.));
   dir=spiralStep(dir);
   float d=readGeometry(texture(geo,uv+offset*vec2(1.,1.7778))).w-z;
   vec3 delta=vec3(offset*2.*f.rt.w*(z+d)+d*screen,d);
   float dist=length(delta)+.00001;
   ao+=sat(dot(delta,nn)/dist-.075)*(.77/(.77+8.*dist*dist));
  }
 }
 if(f.fw.w==23.)ao*=ramp(13.,4.,z-f.eye.w);
 c*=exp(-ao*.4536);
 float blur=clamp((1.-f.eye.w/z)*f.up.w,-.053,.048);

 result=vec4(storeLight(c),storeFocus(blur));
}
