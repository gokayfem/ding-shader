uniform sampler2D img,geo;
layout(location=0) out vec4 result;
vec2 spiralStep(vec2 v){return vec2(-.737*v.x-.676*v.y,.676*v.x-.737*v.y);}
void main(){
 vec2 xy=gl_FragCoord.xy;
 vec2 uv=xy/f.opt.xy;
 vec4 a=texture(img,uv);a.w=readFocus(a.w);
 float radius=abs(a.w);
 float phi=hash(vec2(xy)+f.opt.w)*tau;
 vec2 dir=vec2(cos(phi),sin(phi));
 vec3 c=readLight(a.xyz);
 if(radius*f.opt.x>.421){
  float w=1.;
  int count=int(min(24.,5.+radius*f.opt.x*1.2));
  for(int j=0;j<count;j++){
   float r=pow((float(j)+.54)/float(count),.413);
   vec4 b=vec4(texture(img,uv+radius*dir*vec2(1.,1.77778)*r));
   b.w=readFocus(b.w);
   float k=a.w<0.?1.:ramp(.362,.793,b.w/radius);
   c+=readLight(b.xyz)*k;w+=k;dir=spiralStep(dir);
  }c/=w;
 }


 result=vec4(storeLight(c),sat(radius*110.));
}
