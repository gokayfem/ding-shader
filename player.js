import {renderer} from './renderer.js';

const $=id=>document.getElementById(id);
const stage=$('theater'), music=$('music'), seek=$('seek'), canvas=document.querySelector('canvas');
const end=120;
const settings=[[640,1],[960,1],[1280,1],[1280,2],[1600,2],[1920,2]];
const fixed={eco:0,low:1,med:3,hd:5};
let gpu,playing=false,ready=false,cover=true,position=0,frame=-1,raf,controlsTimer,toastTimer;
let silent=false,origin=0,level=3,played=0,missed=0,dragging=false,resume=false;
const clamp=t=>Math.max(0,Math.min(end,t));
const stamp=t=>Math.floor(t/60)+':'+String(Math.floor(t)%60).padStart(2,'0');
const now=()=>silent?(performance.now()-origin)/1000:music.currentTime;
function icon(id,name,title){
  const b=$(id);
  b.querySelector('use').setAttribute('href','#'+name);
  b.setAttribute('aria-label',title);
  b.title=title;
}
function status(text,permanent=false){
  clearTimeout(toastTimer);
  $('status').textContent=text;
  $('status').hidden=false;
  if(!permanent)toastTimer=setTimeout(()=>$('status').hidden=true,3500);
}
function controls(){
  clearTimeout(controlsTimer);
  stage.classList.remove('resting');
  if(playing&&!dragging)controlsTimer=setTimeout(()=>{
    if(!dragging&&playing&&document.activeElement!==$('resolution'))stage.classList.add('resting');
  },1850);
}
function transport(){
  if(!dragging)seek.value=position;
  seek.style.setProperty('--progress',(position/end*100)+'%');
  seek.setAttribute('aria-valuetext',stamp(position)+' of 2:00');
  $('time').firstChild.nodeValue=stamp(position)+' ';
}
function render(force=false){
  const id=cover?62:Math.min(2879,Math.floor(position*24));
  if(!force&&frame===id)return;
  if(!force&&frame>=0&&playing&&!dragging&&$('resolution').value==='auto'){
    const advance=id-frame;
    if(advance>1)missed+=Math.min(6,advance-1);
    if(++played>32||missed>7){
      if(missed>=4&&level>0)level--;
      played=0;missed=0;
    }
  }
  frame=id;
  const [w,k]=settings[fixed[$('resolution').value]??level];
  const shift=cover&&matchMedia('(min-aspect-ratio: 6/5)').matches?-.219:0;
  gpu.draw(id/24,w,dragging?1:!playing&&k>1?4:k,shift);
  transport();
}
function tick(){
  if(!playing)return;
  position=clamp(now());
  if(position>=end||(!silent&&music.ended)){finish();return}
  render();
  raf=requestAnimationFrame(tick);
}
function removeCover(){
  cover=false;
  stage.classList.remove('intro');
}
function pause(){
  playing=false;cancelAnimationFrame(raf);
  if(!silent)music.pause();
  if(!cover)render(true);
  icon('toggle',position>=end?'repeat':'start',position>=end?'Replay':'Play (Space)');
  controls();
}
function finish(){
  if(!playing)return;
  position=end;
  pause();
}
function start(){
  if(!ready||playing)return;
  if(position>=end||cover)position=0;
  removeCover();
  transport();
  playing=true;missed=played=0;
  icon('toggle','stop','Pause (Space)');
  controls();
  if(silent)origin=performance.now()-position*1000;
  else {
    music.currentTime=position;
    music.play().catch(err=>{
      if(!playing||err.name==='AbortError')return;
      if(err.name==='NotAllowedError'){pause();status('Select Play to start the sound.');return}
      fallback();
    });
  }
  tick();
}
function fallback(){
  if(silent)return;
  silent=true;music.pause();
  origin=performance.now()-position*1000;
  $('volume').hidden=true;
  status('Audio unavailable. Playing without sound.');
}
function jump(t){
  if(!ready)return;
  removeCover();
  position=clamp(t);
  if(silent)origin=performance.now()-position*1000;
  else if(!dragging)music.currentTime=position;
  if(!playing)icon('toggle',position>=end?'repeat':'start',position>=end?'Replay':'Play (Space)');
  missed=played=0;
  render(true);controls();
}
function toggle(){playing?pause():start()}
function audio(){
  music.muted=!music.muted;
  icon('volume',music.muted?'quiet':'loud',music.muted?'Unmute (M)':'Mute (M)');
  controls();
}
async function fullscreen(){
  try{
    if(document.fullscreenElement)await document.exitFullscreen();
    else if(document.webkitFullscreenElement)await document.webkitExitFullscreen();
    else await (stage.requestFullscreen||stage.webkitRequestFullscreen).call(stage);
  }catch{status('Fullscreen is unavailable in this browser.')}
}
function fullscreenIcon(){
  const active=document.fullscreenElement||document.webkitFullscreenElement;
  icon('full',active?'shrink':'expand',active?'Exit fullscreen (F)':'Enter fullscreen (F)');
  controls();
}
if(!stage.requestFullscreen&&!stage.webkitRequestFullscreen)$('full').remove();
else $('full').onclick=fullscreen;
$('watch').onclick=start;
$('toggle').onclick=toggle;
$('volume').onclick=audio;
$('restart').onclick=()=>{jump(0);start()};
$('picture').onclick=toggle;
$('resolution').onchange=()=>{
  $('resolution').blur();
  if(ready)render(true);
  controls();
};
music.addEventListener('ended',()=>{if(!silent)finish()});
music.addEventListener('error',()=>{if(playing)fallback()});
seek.addEventListener('pointerdown',()=>{
  resume=playing;
  if(playing)pause();
  dragging=true;
});
function release(){
  if(!dragging)return;
  dragging=false;
  jump(+seek.value);
  if(resume&&position<end)start();
  resume=false;
}
window.addEventListener('pointerup',release);
window.addEventListener('pointercancel',release);
seek.oninput=()=>jump(+seek.value);
stage.addEventListener('pointermove',controls);
stage.addEventListener('focusin',controls);
document.addEventListener('visibilitychange',()=>{if(document.hidden&&playing)pause()});
document.addEventListener('fullscreenchange',fullscreenIcon);
document.addEventListener('webkitfullscreenchange',fullscreenIcon);
window.addEventListener('keydown',e=>{
  if(!ready||e.metaKey||e.altKey||e.ctrlKey||e.target.tagName==='SELECT')return;
  switch(e.key.toLowerCase()){
    case ' ':case 'k':toggle();break;
    case 'r':jump(0);start();break;
    case 'f':if($('full'))fullscreen();break;
    case 'm':audio();break;
    case 'arrowleft':jump(position-5);break;
    case 'arrowright':jump(position+5);break;
    case 'home':jump(0);break;
    case 'end':pause();jump(end);break;
    default:return;
  }
  e.preventDefault();
});
canvas.addEventListener('webglcontextlost',e=>{
  e.preventDefault();ready=false;playing=false;music.pause();cancelAnimationFrame(raf);
  status('Restoring graphics…',true);
});
canvas.addEventListener('webglcontextrestored',()=>location.reload());

// Use a seekable local audio buffer, even on hosts without byte-range support.
async function soundtrack(){
  try{
    const response=await fetch('./shore.m4a');
    if(!response.ok)throw Error('Soundtrack unavailable');
    const data=await response.arrayBuffer();
    music.src=URL.createObjectURL(new Blob([data],{type:'audio/mp4'}));
    music.load();
  }catch{fallback()}
}
window.addEventListener('resize',()=>{if(ready&&cover)render(true)});
async function init(){
  const audioReady=soundtrack();
  gpu=await renderer(canvas);
  // Calibrate once on a short draw after shader compilation. Playback then
  // automatically steps down if the GPU cannot keep up with the soundtrack.
  const gl=canvas.getContext('webgl2');
  const sync=new Uint8Array(4);
  const benchmark=()=>{
    gpu.draw(62/24,960);
    gl.readPixels(0,0,1,1,gl.RGBA,gl.UNSIGNED_BYTE,sync);
  };
  benchmark();
  const begin=performance.now();
  benchmark();benchmark();
  const elapsed=(performance.now()-begin)*.5;
  level=elapsed>34?0:elapsed>18?1:elapsed>11?2:elapsed>7?3:elapsed>5?4:5;
  if(matchMedia('(pointer:coarse)').matches)level=Math.min(level,3);
  render(true);
  if(gl.getError()!==gl.NO_ERROR)throw Error('The graphics driver could not render the first scene.');
  stage.classList.remove('loading');
  await audioReady;
  ready=true;
  $('watch').disabled=false;
  $('watch').querySelector('span').textContent='Play film';
}
init().catch(error=>{
  console.error(error);
  $('watch').disabled=false;
  $('watch').querySelector('span').textContent='Retry';
  $('watch').onclick=()=>location.reload();
  status(error.message.slice(0,164),true);
});
