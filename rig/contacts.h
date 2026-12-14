// Sub-frame list shared by contact particles and close-miked footfalls.
struct Impact {float when; V pos; int player,foot; float force,dir;};
const vector<Impact>& footsteps(){
 static const vector<Impact> impacts=[](){
  vector<Impact> marks;
  constexpr int rate=144;
  Pose before[2]={hero(0),little(0)};
  for(int i=1;i<120*rate;i++){
   float t=i/float(rate);
   for(int j=0;j<2;j++){
    Pose now=j?little(t):hero(t);
    for(int k=0;k<6;k++){
     float first=before[j].raise[k],last=now.raise[k];
     if(first>.043f&&last<=.043f){
       float x=now.x+now.scale*(((k&1)?1:-1)*(1.582f+.203f*(k/2))+now.step[k]);
       float z=now.z+now.scale*(.766f-.82f*(k/2));
       float dir=now.x-before[j].x;
       marks.push_back({t-(.043f-last)/((first-last)*rate),v(x,.006,z),j,k,sat(.21f+(first-last)*42),dir<0?-1.f:1.f});
     }
    }
    before[j]=now;
   }
  }
  return marks;
 }();
 return impacts;
}
void flecks(float t){
 if(t<26.25)return;
 int n=0;
 for(auto& strike:footsteps()){
  n++;
  float d=t-strike.when;
  if(d>.39||d<0)continue;
  float size=strike.player?.57:1;
  bool pool=(t>43&&t<50)||(t>88&&t<95);
  for(int i=0;i<16;i++){
   int h=431*n+11*i;
   float u=(d-.028*rnd(h))/(.111+.218*rnd(h+1));
   if(u<=0||u>=1)continue;
   float a=tau*rnd(h+2);
   float rad=size*(.004+.013*powf(rnd(h+3),2.f))*W(0,.107,.686,1,u);
   float range=size*(.049+.337*u*rnd(h+4));
   float height=size*(pool?.243:.16)*strike.force*(.19+.81*rnd(h+5));
   V point=strike.pos+v(range*(cosf(a)-.651*strike.dir),4*u*(1-u)*height,range*sinf(a));
   V tint=lerp(v(.062,.034,.019),v(.981,.623,.348),rnd(h+7));
   egg(Rig(point).rz(11*u+a),v(rad,rad*1.37,rad),pool?12:6,pool?v(.093,.247,.285):tint,0,6);
  }
 }
}
