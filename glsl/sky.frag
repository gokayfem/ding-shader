
uniform sampler2D noise;
layout(location=0) out vec4 colour;
layout(location=1) out vec4 info;
void main(){
 vec3 d=ray(gl_FragCoord.xy/f.opt.xy*(pass==2?2.:1.)-vec2(f.sx.w,0.)*.5/f.opt.xy);if(pass==2)d.y=-d.y;
 colour=vec4(storeLight(sky(d,noise)),1.);
 info=storeGeometry(vec3(0.),800.);
}
