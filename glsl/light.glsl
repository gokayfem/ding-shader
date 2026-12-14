vec4 ns(sampler2D n,vec2 p){return textureLod(n,(p+.5)/1024.,0.);}
float N(sampler2D n,vec2 p){vec2 a=fract(p);return ns(n,floor(p)+a*a*(3.-2.*a)).r;}
float F(sampler2D n,vec2 p){return .514*N(n,p)+.262*N(n,p*2.07+123.)+.145*N(n,p*4.18)+.079*N(n,p*8.61);}
vec2 shadowUV(vec3 p){vec3 d=p-f.center.xyz;return vec2(dot(d,f.sx.xyz),dot(d,f.sy.xyz))/f.center.w;}
float shadowZ(vec3 p){return .5-dot(p-f.center.xyz,f.light.xyz)/96.;}
vec3 ray(vec2 uv){return normalize(f.fw.xyz+(f.rt.xyz*(2.*uv.x-1.)+f.up.xyz*((1.-2.*uv.y)*.5625))*f.rt.w);}
vec3 sky(vec3 d,sampler2D n){
 float sun=sat(dot(d,f.light.xyz)),y=max(d.y,0.);
 vec2 uv=d.xz/(y+.166)+f.weather.x*vec2(.009,.005);
 float cloud=F(n,uv*1.57);
 vec3 c=mix(vec3(1.16,1.164,.887),vec3(.036,.344,.666),ramp(.0,.512,y));
 float ridge=F(n,uv*vec2(1.86,4.5)+cloud*1.32);
 c=mix(c,vec3(1.837,1.647,1.39)*(1.-.371*ridge),ramp(.471,.746,cloud+.231*ridge)*.82);
 c=mix(c,vec3(.34,.717,1.1),.32);
 c=mix(c,vec3(1.63,.875,.397)+d.y*vec3(-.36,.22,.55),f.weather.z*.753);
 c=mix(c,vec3(.349,.634,.812)+.149*cloud,f.weather.y);
 return c+(1.-f.weather.y)*vec3(1.,.628,.283)*(.25*pow(sun,5.)+2.*pow(sun,30.)+12.*pow(sun,310.)+47.*pow(sun,2020.));
}
