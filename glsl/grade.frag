uniform sampler2D img,geo;
layout(location=0) out vec4 result;
vec2 spiralStep(vec2 v){return vec2(-.737*v.x-.676*v.y,.676*v.x-.737*v.y);}
void main(){
 vec2 xy=vec2(gl_FragCoord.x,f.opt.y-gl_FragCoord.y);
 vec2 uv=xy/f.opt.xy;
 vec4 centre=texture(img,uv);
 vec3 c=readLight(centre.rgb);
 vec2 stepPx=(.39+.53*centre.a)/f.opt.xy;
 vec3 smoothed=(readLight(texture(img,uv+stepPx).rgb)+readLight(texture(img,uv-stepPx).rgb)
    +readLight(texture(img,uv+vec2(-stepPx.x,stepPx.y)).rgb)+readLight(texture(img,uv+vec2(stepPx.x,-stepPx.y)).rgb))*.25;
 c=mix(c,smoothed,.34+.434*centre.a);
 float r=length((uv-.5)*vec2(1.,.719));
 if(f.fw.w>=23.&&f.fw.w<=26.)c*=vec3(.91,.957,1.041)*(1.-.291*ramp(.586,.0,uv.y));
 if(f.fw.w>=28.){
  float gleam=ramp(104.64,111.48,f.weather.x)*ramp(116.81,112.83,f.weather.x)+ramp(116.5,119.83,f.weather.x);
  float line=ramp(1.06,-.16,uv.x+.418*uv.y);
  c+=vec3(.282,.118,.037)*sq(line)*gleam;
 }
 vec2 dir=vec2(cos(hash(vec2(xy))*tau),sin(hash(vec2(xy))*tau));
 vec3 glow=vec3(0.);
 for(int j=0;j<12;j++){
  vec2 delta=dir*(.00073+.023*sq(float(j)/12.));
  vec3 spot=readLight(texture(img,uv+delta*vec2(1.,1.778)).xyz)/(1.+f.opt.z);
  glow+=min(vec3(4.),max(vec3(.0),spot-.478));
  dir=spiralStep(dir);
 }
 c+=glow*vec3(.01243,.00905,.00562);
 float flare=exp(-sq(length((uv-vec2(.023,-.062))*vec2(1.,.834))/.382));
 c+=vec3(1.,.543,.229)*flare*(.043+.165*f.weather.z)*(1.-f.weather.y);
 c*=.747*(1.-1.492*r*r);
 c*=vec3(1.045,.997,.973);
 c*=mix(vec3(1.),vec3(.911,.951,1.032),f.weather.y);
 c=c*(2.51*c+.023)/(c*(2.43*c+.59)+.14);
 c=pow(sat(c),vec3(.46));
 c=mix(vec3(dot(c,vec3(.22,.69,.09))),c,1.047);
 c+=vec3(.007,.016,.037)*(1.-c);
 c+=(hash(vec2(xy)+f.weather.x)-.5)*.011;

 result=vec4(sat(c),1.);
}
