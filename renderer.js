// Each frame comes from the rig, a collection of parametric surfaces and six GPU passes.
const files=['prelude.glsl','light.glsl','scene.vert','scene.frag','depth.frag','screen.vert','sky.frag','ambient.frag','focus.frag','grade.frag'];
async function get(path) {
  const r=await fetch(path);
  if(!r.ok) throw Error(path+' failed to load ('+r.status+')');
  return r;
}
export async function renderer(canvas) {
  const gl=canvas.getContext('webgl2',{antialias:false,alpha:false,depth:false,stencil:false,preserveDrawingBuffer:true,powerPreference:'high-performance'});
  if(!gl) throw Error('This film requires WebGL 2. Enable graphics acceleration and reload.');
  const hdr=gl.getExtension('EXT_color_buffer_float') || gl.getExtension('EXT_color_buffer_half_float');
  const parallel=gl.getExtension('KHR_parallel_shader_compile');
  const src={};
  const [bytes]=await Promise.all([
    get('scene.wasm').then(r=>r.arrayBuffer()),
    ...files.map(async file=>src[file]=await (await get('glsl/'+file)).text())
  ]);
  // The WASI libc has optional diagnostics. The rig has no file or network access.
  const unsupported=()=>8;
  const {instance}=await WebAssembly.instantiate(bytes,{wasi_snapshot_preview1:{fd_write:unsupported,fd_seek:unsupported,fd_close:unsupported}});
  const rig=instance.exports;
  rig._initialize();
  const shaders=new Map();
  function compile(file) {
    if(shaders.has(file))return shaders.get(file);
    const shader=gl.createShader(file.endsWith('vert')?gl.VERTEX_SHADER:gl.FRAGMENT_SHADER);
    const common=file==='sky.frag'||file==='scene.frag'?src['light.glsl']:'';
    const text=src['prelude.glsl'].replace('#version 300 es','#version 300 es\n'+(hdr?'':'#define PACKED_OUTPUT'))+common+src[file];
    gl.shaderSource(shader,text);
    gl.compileShader(shader);
    shaders.set(file,shader);
    return shader;
  }
  const programs={};
  for(const name of ['depth','sky','scene','ambient','focus','grade']){
    const program=gl.createProgram();
    gl.attachShader(program,compile(['scene','depth'].includes(name)?'scene.vert':'screen.vert'));
    gl.attachShader(program,compile(name+'.frag'));
    gl.linkProgram(program);
    programs[name]={program};
  }
  const units={objects:0,noise:1,sh:2,refl:3,img:4,geo:5};
  for(const [name,p] of Object.entries(programs)){
    while(parallel&&!gl.getProgramParameter(p.program,parallel.COMPLETION_STATUS_KHR)) await new Promise(r=>setTimeout(r,16));
    if(!gl.getProgramParameter(p.program,gl.LINK_STATUS)){
      const message=[...shaders].map(([f,s])=>gl.getShaderParameter(s,gl.COMPILE_STATUS)?'':f+' '+gl.getShaderInfoLog(s)).join('');
      throw Error('Shader '+name+' could not link. '+gl.getProgramInfoLog(p.program)+message);
    }
    gl.useProgram(p.program);
    const scene=gl.getUniformBlockIndex(p.program,'Scene');
    if(scene!==gl.INVALID_INDEX)gl.uniformBlockBinding(p.program,scene,0);
    for(const [k,v] of Object.entries(units))gl.uniform1i(gl.getUniformLocation(p.program,k),v);
    p.base=gl.getUniformLocation(p.program,'base');
    p.pass=gl.getUniformLocation(p.program,'pass');
  }
  for(const shader of shaders.values())gl.deleteShader(shader);
  const sceneBuffer=gl.createBuffer();
  gl.bindBuffer(gl.UNIFORM_BUFFER,sceneBuffer);
  gl.bufferData(gl.UNIFORM_BUFFER,400,gl.DYNAMIC_DRAW);
  gl.bindBufferBase(gl.UNIFORM_BUFFER,0,sceneBuffer);
  const bind=(unit,t)=>{
    gl.activeTexture(gl.TEXTURE0+unit);
    gl.bindTexture(gl.TEXTURE_2D,t);
  };
  function texture(w,h,format,filter=gl.LINEAR,wrap=gl.CLAMP_TO_EDGE){
    const t=gl.createTexture();
    bind(6,t);
    gl.texStorage2D(gl.TEXTURE_2D,1,format,w,h);
    for(const mode of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T])gl.texParameteri(gl.TEXTURE_2D,mode,wrap);
    for(const mode of [gl.TEXTURE_MIN_FILTER,gl.TEXTURE_MAG_FILTER])gl.texParameteri(gl.TEXTURE_2D,mode,filter);
    return t;
  }
  const noise=texture(1024,1024,gl.RGBA8,gl.LINEAR,gl.REPEAT);
  const pixels=new Uint8Array(1024*1024*4);
  for(let i=0;i<pixels.length;i++){
    let a=Math.imul(i,2654435761);
    a=Math.imul(a^(a>>>16),0x7feb352d);a=Math.imul(a^(a>>>15),0x846ca68b);
    pixels[i]=(a^(a>>>16))>>>24;
  }
  gl.texSubImage2D(gl.TEXTURE_2D,0,0,0,1024,1024,gl.RGBA,gl.UNSIGNED_BYTE,pixels);
  bind(1,noise);
  const objects=texture(1024,100,gl.RGBA32F,gl.NEAREST);
  bind(0,objects);
  const targets=[];
  function buffer(w,h,n,z=false){
    const fb=gl.createFramebuffer(),colors=[],attachments=[];
    gl.bindFramebuffer(gl.FRAMEBUFFER,fb);
    for(let i=0;i<n;i++){
      const tex=texture(w,h,hdr?gl.RGBA16F:gl.RGBA8);
      gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0+i,gl.TEXTURE_2D,tex,0);
      colors.push(tex);attachments.push(gl.COLOR_ATTACHMENT0+i);
    }
    gl.drawBuffers(n?attachments:[gl.NONE]);
    if(!n)gl.readBuffer(gl.NONE);
    let depth;
    if(z) {
      depth=texture(w,h,gl.DEPTH_COMPONENT24);
      gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE);
      gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_COMPARE_FUNC,gl.LEQUAL);
      gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.TEXTURE_2D,depth,0);
    }
    if(gl.checkFramebufferStatus(gl.FRAMEBUFFER)!==gl.FRAMEBUFFER_COMPLETE)throw Error('Your GPU cannot create the required render targets.');
    const target={w,h,fb,colors,depth};targets.push(target);
    return target;
  }
  let width=0,height=0,shadow,reflection,view,ao,focus,quality;
  function resize(w){
    if(width===w)return;
    for(const b of targets){
      gl.deleteFramebuffer(b.fb);
      b.colors.forEach(c=>gl.deleteTexture(c));
      if(b.depth)gl.deleteTexture(b.depth);
    }
    targets.length=0;
    width=canvas.width=w;height=canvas.height=w*9/16;
    quality=(width>=1472)?2:(width>=928)?1:0;
    const res=[1024,1536,2048][quality];
    shadow=buffer(res,res,0,true);
    reflection=buffer(width/2,height/2,1,true);
    view=buffer(width,height,2,true);
    ao=buffer(width,height,1);focus=buffer(width,height,1);
  }
  const meshes=new Map();
  function grid(w,h){
    const key=w*1024+h;
    if(meshes.has(key))return meshes.get(key);
    const vao=gl.createVertexArray();
    gl.bindVertexArray(vao);
    const vertices=new Float32Array((w+1)*(h+1)*2);
    const indices=new Uint32Array(w*h*6);
    for(let y=0,i=0;y<=h;y++)for(let x=0;x<=w;x++){
      vertices[i++]=x/w;vertices[i++]=y/h;
    }
    for(let y=0,i=0;y<h;y++)for(let x=0;x<w;x++){
      const k=y*(w+1)+x;
      indices[i++]=k;indices[i++]=k+1;indices[i++]=k+w+1;
      indices[i++]=k+1;indices[i++]=k+w+2;indices[i++]=k+w+1;
    }
    gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());
    gl.bufferData(gl.ARRAY_BUFFER,vertices,gl.STATIC_DRAW);
    gl.enableVertexAttribArray(0);
    gl.vertexAttribPointer(0,2,gl.FLOAT,false,0,0);
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());
    gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,indices,gl.STATIC_DRAW);
    meshes.set(key,vao);return vao;
  }
  function target(b) {
    gl.bindFramebuffer(gl.FRAMEBUFFER,b?b.fb:null);
    gl.viewport(0,0,b?b.w:width,b?b.h:height);
    if(b?.depth){
      gl.enable(gl.DEPTH_TEST);
      gl.clear(gl.DEPTH_BUFFER_BIT);
    }else gl.disable(gl.DEPTH_TEST);
  }
  function use(p,pass=0){
    gl.useProgram(p.program);gl.uniform1i(p.pass,pass);
  }
  function quad(p,pass){
    use(p,pass);
    gl.bindVertexArray(null);
    gl.drawArrays(gl.TRIANGLES,0,3);
  }
  function geometry(p,batches,pass){
    use(p,pass);
    for(let j=0;j<batches.length;j+=4){
      const n=batches[j+3];
      if(!n)continue;
      const w=batches[j],h=batches[j+1];
      if(pass && h>=96)break;
      gl.bindVertexArray(grid(w,h));
      gl.uniform1i(p.base,batches[j+2]);
      gl.drawElementsInstanced(gl.TRIANGLES,w*h*6,gl.UNSIGNED_INT,0,n);
    }
  }
  function draw(t,w,samples=1,shift=0){
    resize(w);
    const index=Math.max(0,Math.min(2879,Math.floor(t*24+1e-5)));
    for(let sample=0;sample<samples;sample++) shutter(index,sample,samples,shift);
    bind(4,focus.colors[0]);target(null);quad(programs.grade);
  }
  function shutter(index,sample,samples,shift){
    const count=rig.scene(index,quality,sample,samples,shift!==0?1:0);
    const mem=rig.memory.buffer;
    const frame=new Float32Array(mem,rig.frame(),100);
    const batches=new Uint32Array(mem,rig.batches(),count*4);
    frame[23]+=shift*width;frame[36]=width;frame[37]=height;frame[39]=sample*91.827;
    gl.bufferSubData(gl.UNIFORM_BUFFER,0,frame);
    const n=batches[batches.length-1]+batches[batches.length-2];
    const lines=Math.ceil(n*10/1024);
    bind(0,objects);
    gl.texSubImage2D(gl.TEXTURE_2D,0,0,0,1024,lines,gl.RGBA,gl.FLOAT,new Float32Array(mem,rig.data_ptr(),4096*lines));
    target(shadow);geometry(programs.depth,batches,1);
    bind(2,shadow.depth);bind(3,noise);
    target(reflection);quad(programs.sky,2);geometry(programs.scene,batches,2);
    bind(3,reflection.colors[0]);target(view);quad(programs.sky,0);geometry(programs.scene,batches,0);
    bind(4,view.colors[0]);bind(5,view.colors[1]);target(ao);quad(programs.ambient);
    bind(4,ao.colors[0]);target(focus);
    if(sample){
      gl.enable(gl.BLEND);
      gl.blendColor(0,0,0,1/(1+sample));
      gl.blendFunc(gl.CONSTANT_ALPHA,gl.ONE_MINUS_CONSTANT_ALPHA);
    }
    quad(programs.focus);
    gl.disable(gl.BLEND);
  }
  return {draw};
}
