// gallery_page.h  -  replacement for the HTML_PAGE block in the CLICKY sketch.
// Delete the old "static const char HTML_PAGE[] PROGMEM = R"rawhtml( ... )rawhtml";" block from the .ino
// and either paste this whole block there, or put this file next to the .ino and add:  #include "gallery_page.h"

static const char HTML_PAGE[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>CLICKY Gallery</title>
<style>
  *{box-sizing:border-box;margin:0;padding:0}
  body{font-family:system-ui,sans-serif;background:#111;color:#eee;padding:16px;padding-bottom:20px}
  h1{font-size:1.3rem;margin-bottom:4px;color:#fff}
  .sub{font-size:.8rem;color:#888;margin-bottom:4px}
  .hint{font-size:.72rem;color:#666;margin-bottom:8px}
  .tagline{font-size:.8rem;color:#6366f1;font-style:italic;margin-bottom:16px;letter-spacing:.03em}
  .toolbar{display:flex;gap:8px;flex-wrap:wrap;margin-bottom:16px;align-items:center}
  button{padding:8px 16px;border:none;border-radius:8px;cursor:pointer;font-size:.85rem;font-weight:600}
  .btn-dl{background:#2563eb;color:#fff}
  .btn-del{background:#dc2626;color:#fff}
  .btn-stop{background:#374151;color:#eee}
  .btn-all{background:#7c3aed;color:#fff}
  button:disabled{opacity:.4;cursor:not-allowed}
  .sel-count{font-size:.85rem;color:#aaa;margin-left:4px}
  .zip-progress{display:none;margin:-4px 0 16px 0;background:#1e1e1e;border:1px solid #2d3748;border-radius:8px;padding:10px 12px}
  .zip-progress.active{display:block}
  .zip-row{display:flex;align-items:center;justify-content:space-between;gap:10px;margin-bottom:8px}
  .zip-label{font-size:.8rem;color:#ddd;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
  .zip-percent{font-size:.8rem;color:#93c5fd;font-weight:700;min-width:42px;text-align:right}
  .zip-track{height:8px;background:#111827;border-radius:999px;overflow:hidden}
  .zip-bar{height:100%;width:0;background:#2563eb;border-radius:999px;transition:width .2s ease}
  .zip-progress.indeterminate .zip-bar{width:45%;animation:zipmove 1.1s ease-in-out infinite}
  @keyframes zipmove{0%{transform:translateX(-110%)}100%{transform:translateX(240%)}}

  .grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(140px,1fr));gap:12px}
  .card{position:relative;background:#1e1e1e;border-radius:10px;overflow:hidden;cursor:pointer;display:block;
        user-select:none;-webkit-user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
  .card.sel{outline:3px solid #2563eb}
  .box{position:relative;width:100%;aspect-ratio:4/3;background:#2a2a2a;overflow:hidden}
  .box img{width:100%;height:100%;object-fit:cover;display:block;opacity:0;transition:opacity .25s;pointer-events:none}
  .box img.ok{opacity:1}
  .box .ph{position:absolute;inset:0;display:none;align-items:center;justify-content:center;font-size:.7rem;color:#777;text-align:center;padding:6px}
  .card.failed .box img{display:none}
  .card.failed .box .ph{display:flex}
  .box.vid{display:flex;flex-direction:column;align-items:center;justify-content:center;background:#221a33}
  .vicon{font-size:2rem;line-height:1}
  .vtxt{font-size:.7rem;letter-spacing:.15em;color:#a78bfa;margin-top:6px}
  .tick{position:absolute;top:6px;left:6px;width:24px;height:24px;border-radius:50%;background:rgba(0,0,0,.45);
        border:2px solid #fff;display:none;align-items:center;justify-content:center;color:#fff;font-size:14px;font-weight:700;z-index:2}
  body.selmode .tick{display:flex}
  .card.sel .tick{background:#2563eb;border-color:#2563eb}
  .card.pressing .box::after{content:"";position:absolute;inset:0;background:rgba(37,99,235,.5);animation:hold .5s linear forwards;z-index:1}
  @keyframes hold{from{clip-path:inset(100% 0 0 0)}to{clip-path:inset(0 0 0 0)}}
  .card-footer{display:flex;align-items:center;gap:6px;padding:6px 8px}
  .fname{font-size:.75rem;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;color:#ccc;flex:1;min-width:0}
  .badge{font-size:.65rem;background:#7c3aed;color:#fff;border-radius:4px;padding:1px 5px;flex-shrink:0}
  .empty{color:#666;text-align:center;padding:40px;grid-column:1/-1}
  .toast{position:fixed;bottom:24px;left:50%;transform:translateX(-50%);background:#22c55e;color:#fff;
         padding:10px 20px;border-radius:10px;font-weight:600;opacity:0;transition:opacity .4s;pointer-events:none;z-index:3001;
         max-width:90vw;text-align:center}
  .toast.show{opacity:1}
  .credit{display:block;width:fit-content;margin-top:24px;font-size:.75rem;color:#bbb;line-height:1.5;
          background:rgba(0,0,0,.65);padding:6px 10px;border-radius:8px}

  @media(max-width:600px){.grid{grid-template-columns:repeat(3,1fr);gap:6px}.card-footer{padding:5px 6px}.fname{font-size:.68rem}}

  /* ---------- SD card usage ---------- */
  .sdcard{display:flex;align-items:center;justify-content:space-between;gap:12px;background:#1c1c1e;border-radius:12px;padding:9px 14px;margin-bottom:12px}
  .sd-title{font-size:.95rem;font-weight:500;color:#fff;line-height:1.2}
  .sd-left{min-width:0}
  .sd-pct{font-size:.75rem;color:#5b8def;margin-top:1px}
  .sd-right{flex:0 0 auto;display:flex;flex-direction:column;align-items:stretch;text-align:right}
  .sd-nums{font-size:.75rem;color:#eee;white-space:nowrap;line-height:1.2}
  .sd-track{height:6px;border-radius:999px;background:#4a3d54;overflow:hidden;margin-top:5px}
  .sd-fill{height:100%;width:0;background:#a97fb0;border-radius:999px;transition:width .5s ease}
  .sd-free{font-size:.72rem;color:#999;margin-top:6px;white-space:nowrap}

  /* ---------- video thumbnails ---------- */
  .box.vid img{position:absolute;inset:0}
  .box.vid.has .vicon,.box.vid.has .vtxt{display:none}
  .box.vid.has::before{content:"\25B6";position:absolute;left:50%;top:50%;width:34px;height:34px;margin:-17px 0 0 -17px;border-radius:50%;
       background:rgba(0,0,0,.55);color:#fff;display:flex;align-items:center;justify-content:center;font-size:13px;padding-left:2px;z-index:1}
  .vdur{position:absolute;right:6px;bottom:6px;font-size:.65rem;background:rgba(0,0,0,.65);color:#fff;border-radius:4px;padding:1px 5px;z-index:1}

  /* ---------- full-screen viewer ---------- */
  #viewer{display:none;position:fixed;inset:0;background:#000;z-index:2000;color:#fff;user-select:none;-webkit-user-select:none;
          -webkit-touch-callout:none;touch-action:none;overscroll-behavior:contain}
  #viewer.open{display:block}
  #stage{position:absolute;left:0;right:0;top:0;bottom:92px;overflow:hidden;touch-action:none}
  #viewer.nochrome #stage{bottom:0}
  #pan{position:absolute;inset:0;will-change:transform;transform-origin:50% 50%}
  #pan img,#pan canvas{position:absolute;inset:0;width:100%;height:100%;object-fit:contain;pointer-events:none;-webkit-user-drag:none}
  #vimg{transition:opacity .15s}
  #vcan{display:none}
  #vtop{position:absolute;left:0;right:0;top:0;display:flex;align-items:center;gap:8px;padding:10px 12px;
        background:linear-gradient(rgba(0,0,0,.75),rgba(0,0,0,0));z-index:3;transition:opacity .2s}
  .vbtn{background:rgba(255,255,255,.16);color:#fff;border:none;border-radius:999px;min-width:40px;height:40px;padding:0 14px;font-size:.95rem;cursor:pointer}
  .vbtn.on{background:#2563eb}
  .vbtn.red{background:rgba(220,38,38,.85)}
  #vmeta{flex:1;min-width:0;text-align:center;line-height:1.25}
  #vcount{font-size:.9rem;font-weight:600}
  #vname{font-size:.7rem;color:#bbb;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
  #strip{position:absolute;left:0;right:0;bottom:0;height:92px;display:flex;align-items:center;gap:8px;
         padding:0 calc(50% - 32px);overflow-x:auto;overflow-y:hidden;background:#000;z-index:3;transition:opacity .2s;
         scrollbar-width:none;touch-action:pan-x}
  #strip::-webkit-scrollbar{display:none}
  .sit{flex:0 0 auto;width:56px;height:74px;border-radius:6px;background:#222;overflow:hidden;opacity:.6;cursor:pointer;
       display:flex;align-items:center;justify-content:center;font-size:1.3rem;transition:transform .15s,opacity .15s}
  .sit img{width:100%;height:100%;object-fit:cover;display:block}
  .sit.cur{opacity:1;transform:scale(1.14);outline:2px solid #fff;z-index:1}
  .sit.v{background:#221a33}
  .sit{position:relative}
  .sit.v::after{content:"\25B6";position:absolute;left:50%;top:50%;width:22px;height:22px;margin:-11px 0 0 -11px;border-radius:50%;background:rgba(0,0,0,.6);color:#fff;display:flex;align-items:center;justify-content:center;font-size:9px;padding-left:1px}
  #vctl{display:none;position:absolute;left:12px;right:12px;bottom:104px;align-items:center;gap:10px;padding:8px 12px;
        background:rgba(0,0,0,.6);border-radius:12px;z-index:3;transition:opacity .2s}
  #vplay{background:none;color:#fff;font-size:1.1rem;padding:0 6px;min-width:32px}
  #vseek{flex:1;min-width:0;accent-color:#2563eb}
  #vtime{font-size:.72rem;color:#ddd;white-space:nowrap;font-variant-numeric:tabular-nums}
  #viewer.nochrome #vtop,#viewer.nochrome #strip,#viewer.nochrome #vctl{opacity:0;pointer-events:none}
  #vspin{display:none;position:absolute;inset:0;flex-direction:column;align-items:center;justify-content:center;gap:12px;pointer-events:none;z-index:2}
  #vring{width:38px;height:38px;border:4px solid rgba(255,255,255,.25);border-top-color:#fff;border-radius:50%;animation:spin 0.9s linear infinite}
  @keyframes spin{to{transform:rotate(360deg)}}
  #vmsg{font-size:.85rem;color:#ddd;text-align:center;padding:0 20px}
  .nav{display:none;position:absolute;top:50%;transform:translateY(-50%);width:44px;height:64px;border-radius:10px;
       background:rgba(255,255,255,.14);color:#fff;font-size:1.8rem;z-index:2;padding:0}
  #vprev{left:8px}#vnext{right:8px}
  @media(hover:hover) and (pointer:fine){.nav{display:block}}

  @media(prefers-color-scheme:light){
    body{background:#f3f4f6;color:#111}
    .card{background:#fff}.fname{color:#444}.empty{color:#999}
    .btn-stop{background:#e5e7eb;color:#333}
    .box{background:#e5e7eb}.box.vid{background:#ede9fe}
    .zip-progress{background:#fff;border-color:#e5e7eb}
    .zip-label{color:#333}.zip-track{background:#e5e7eb}
    .credit{color:#444;background:rgba(255,255,255,.8)}
    .sdcard{background:#fff}.sd-title{color:#111}.sd-nums{color:#333}.sd-track{background:#e5d9ec}.sd-free{color:#666}
  }
</style>
</head>
<body>
<h1>CLICKY Gallery</h1>
<p class="sub" id="sub">Loading...</p>
<p class="hint">Tap to open &middot; hold 0.5 s to select</p>
<p class="tagline">A photo is forever, diamonds ke advertisment se churai hue line</p>
<div class="sdcard">
  <div class="sd-left">
    <div class="sd-title">SD card</div>
    <div class="sd-pct" id="sd-pct">Reading card...</div>
  </div>
  <div class="sd-right">
    <div class="sd-nums" id="sd-nums">-- / --</div>
    <div class="sd-track"><div class="sd-fill" id="sd-fill"></div></div>
  </div>
</div>
<div class="toolbar">
  <button class="btn-dl"  id="btn-dl"  onclick="downloadSelected()" disabled>Download selected</button>
  <button class="btn-del" id="btn-del" onclick="deleteSelected()"   disabled>Delete selected</button>
  <button class="btn-all" id="btn-selall" onclick="toggleSelectAll()">Select all</button>
  <button class="btn-stop" onclick="stopWifi()">Stop WiFi</button>
  <span class="sel-count" id="sel-count"></span>
</div>
<div class="zip-progress" id="zip-progress">
  <div class="zip-row">
    <span class="zip-label" id="zip-label">Preparing ZIP...</span>
    <span class="zip-percent" id="zip-percent"></span>
  </div>
  <div class="zip-track"><div class="zip-bar" id="zip-bar"></div></div>
</div>
<div class="grid" id="grid"></div>
<div class="toast" id="toast"></div>
<div class="credit">Made by:<br>Devarshi Bohra</div>

<div id="viewer">
  <div id="stage">
    <div id="pan"><img id="vimg" draggable="false" alt=""><canvas id="vcan" width="320" height="240"></canvas></div>
    <div id="vspin"><div id="vring"></div><div id="vmsg"></div></div>
    <button class="nav" id="vprev">&#8249;</button>
    <button class="nav" id="vnext">&#8250;</button>
  </div>
  <div id="vtop">
    <button class="vbtn" id="vclose">&#10005;</button>
    <div id="vmeta"><div id="vcount"></div><div id="vname"></div></div>
    <button class="vbtn" id="vsel">Select</button>
    <button class="vbtn" id="vdl">&#11015;</button>
    <button class="vbtn red" id="vdel">&#128465;</button>
  </div>
  <div id="vctl">
    <button id="vplay">&#9654;</button>
    <input type="range" id="vseek" min="0" max="1000" value="0">
    <span id="vtime">0:00 / 0:00</span>
  </div>
  <div id="strip"></div>
</div>

<script>
let files=[],queue=[],active=0,paused=false,zipBusy=false;
const MAXPAR=3;                       // the board serves one request at a time; keep the queue short
const $=id=>document.getElementById(id);
const enc=encodeURIComponent;
const base=f=>f.substring(f.lastIndexOf('/')+1);
const isVideo=f=>/\.avi$/i.test(f);
const num=f=>{const m=base(f).match(/(\d+)/);return m?parseInt(m[1],10):0;};
const esc=s=>s.replace(/[&<>\x22\x27]/g,c=>'&#'+c.charCodeAt(0)+';');
const clamp=(v,a,b)=>Math.min(b,Math.max(a,v));
const SID=Date.now().toString(36);                 // lets the browser cache images during THIS session only
const url=f=>'/download?f='+enc(f)+'&s='+SID;
const thumbs={},vdur={},failed=new Set(),sel=new Set(),cardMap=new Map();
const grid=$('grid');

/* ================= grid: lazy loading ================= */
const io=new IntersectionObserver(es=>{
  es.forEach(e=>{if(e.isIntersecting){io.unobserve(e.target);queue.push(e.target);}});
  pump();
},{rootMargin:'300px'});
function pump(){
  while(!paused&&!V.open&&active<MAXPAR&&queue.length){
    const img=queue.shift();active++;
    if(img.classList.contains('vid')){videoThumb(img).catch(()=>{}).then(()=>{active--;pump();});continue;}
    img.onload=()=>{img.classList.add('ok');makeThumb(img,img.dataset.f);active--;pump();};
    img.onerror=()=>{active--;if(!img.dataset.retry){img.dataset.retry='1';setTimeout(()=>{queue.push(img);pump();},1500);}else{img.closest('.card').classList.add('failed');}pump();};
    img.src=img.dataset.src;
  }
}
function requeue(){
  document.querySelectorAll('img[data-src]').forEach(i=>{if(!i.getAttribute('src')&&!i.closest('.failed')&&!queue.includes(i))queue.push(i);});
  document.querySelectorAll('.box.vid:not([data-done]):not(.has)').forEach(b=>{if(!queue.includes(b))queue.push(b);});
  pump();
}

async function load(){
  try{
    const r=await fetch('/list',{cache:'no-store'});
    const j=await r.json();
    files=j.f;
  }catch(e){files=[];toast('Could not load file list','#ef4444');}
  files.sort((a,b)=>{const va=isVideo(a),vb=isVideo(b);if(va!==vb)return va?1:-1;return num(b)-num(a);});
  sel.clear();
  render();
  loadInfo();
}

function render(){
  queue=[];cardMap.clear();
  const photos=files.filter(f=>!isVideo(f)).length,videos=files.length-photos;
  $('sub').textContent=files.length?(photos+' photo'+(photos!==1?'s':'')+' \u00b7 '+videos+' video'+(videos!==1?'s':'')):'SD card has no photos or videos';
  if(!files.length){grid.innerHTML='<p class="empty">No files found.</p>';updateToolbar();return;}
  grid.innerHTML=files.map(f=>{
    const b=esc(base(f)),v=esc(f),u=esc(url(f)),s=sel.has(f)?' sel':'';
    if(isVideo(f)){
      return `<div class="card${s}" data-f="${v}"><div class="box vid"><div class="vicon">&#127916;</div><div class="vtxt">VIDEO</div><span class="tick">&#10003;</span></div>
        <div class="card-footer"><span class="badge">VID</span><span class="fname">${b}</span></div></div>`;
    }
    return `<div class="card${s}" data-f="${v}"><div class="box"><img data-src="${u}" data-f="${v}" alt="${b}" draggable="false"><span class="ph">Could not load<br>image</span><span class="tick">&#10003;</span></div>
      <div class="card-footer"><span class="fname">${b}</span></div></div>`;
  }).join('');
  grid.querySelectorAll('.card').forEach(c=>cardMap.set(c.dataset.f,c));
  grid.querySelectorAll('img[data-src]').forEach(i=>io.observe(i));
  grid.querySelectorAll('.box.vid').forEach(b=>{const f=b.closest('.card').dataset.f;if(thumbs[f])applyVThumb(f);else io.observe(b);});
  updateToolbar();
}

/* ================= selection: hold 1.5 s, then tap more ================= */
let lpTimer=null,lpCard=null,lpFired=false,lpX=0,lpY=0;
function lpCancel(){clearTimeout(lpTimer);if(lpCard)lpCard.classList.remove('pressing');lpCard=null;}
grid.addEventListener('pointerdown',e=>{
  if(e.button>0)return;
  const c=e.target.closest('.card');if(!c)return;
  lpFired=false;lpCard=c;lpX=e.clientX;lpY=e.clientY;
  c.classList.add('pressing');
  lpTimer=setTimeout(()=>{
    lpFired=true;c.classList.remove('pressing');
    toggleSel(c.dataset.f);
    if(navigator.vibrate)navigator.vibrate(30);
  },500);
});
grid.addEventListener('pointermove',e=>{if(lpCard&&Math.hypot(e.clientX-lpX,e.clientY-lpY)>10)lpCancel();});
['pointerup','pointercancel','pointerleave'].forEach(t=>grid.addEventListener(t,lpCancel));
grid.addEventListener('click',e=>{
  const c=e.target.closest('.card');if(!c)return;
  if(lpFired){lpFired=false;return;}                  // this click is the end of a long-press
  if(sel.size)toggleSel(c.dataset.f);                 // selection mode: tap = select / deselect
  else openViewer(files.indexOf(c.dataset.f));        // normal mode: tap = open full screen
});
grid.addEventListener('contextmenu',e=>e.preventDefault());

function toggleSel(f){
  if(sel.has(f))sel.delete(f);else sel.add(f);
  const c=cardMap.get(f);if(c)c.classList.toggle('sel',sel.has(f));
  updateToolbar();
}
function selected(){return[...sel];}
function updateToolbar(){
  const n=sel.size,any=n>0;
  document.body.classList.toggle('selmode',any);
  $('btn-dl').disabled=!any||zipBusy;
  $('btn-del').disabled=!any||zipBusy;
  $('sel-count').textContent=any?n+' selected':'';
  $('btn-selall').textContent=(files.length>0&&n===files.length)?'Deselect all':'Select all';
  updSelBtn();
}
function toggleSelectAll(){
  if(!files.length)return;
  if(sel.size===files.length)sel.clear();else files.forEach(f=>sel.add(f));
  cardMap.forEach((c,f)=>c.classList.toggle('sel',sel.has(f)));
  updateToolbar();
}

function toast(msg,color='#22c55e'){
  const el=$('toast');
  el.textContent=msg;el.style.background=color;
  el.classList.add('show');setTimeout(()=>el.classList.remove('show'),3500);
}
function isIOS(){return/iPad|iPhone|iPod/.test(navigator.userAgent)&&!window.MSStream;}
function setZipProgress(show,label,pct){
  const wrap=$('zip-progress'),bar=$('zip-bar'),txt=$('zip-label'),num=$('zip-percent');
  if(!wrap)return;
  wrap.classList.toggle('active',!!show);
  wrap.classList.toggle('indeterminate',show&&pct==null);
  if(label)txt.textContent=label;
  if(pct==null){num.textContent='';bar.style.width='0%';}
  else{const p=Math.max(0,Math.min(100,Math.round(pct)));num.textContent=p+'%';bar.style.width=p+'%';}
}
function triggerBlobDownload(blob,name){
  const u=URL.createObjectURL(blob);
  const a=document.createElement('a');a.href=u;a.download=name;
  document.body.appendChild(a);a.click();a.remove();
  setTimeout(()=>URL.revokeObjectURL(u),2000);
}
function downloadOne(f){
  const u='/download?f='+enc(f);
  if(isIOS()){window.open(u,'_blank');}
  else{const a=document.createElement('a');a.href=u;a.download=base(f);document.body.appendChild(a);a.click();a.remove();}
}

async function downloadSelected(){
  const sel2=selected();if(!sel2.length)return;
  if(zipBusy)return;
  if(sel2.length===1){downloadOne(sel2[0]);return;}

  zipBusy=true;updateToolbar();
  paused=true;queue=[];                             // stop image requests while the ZIP streams
  setZipProgress(true,'Preparing ZIP...',null);
  toast('Preparing '+sel2.length+' files as one ZIP. Keep this page open.','#2563eb');
  try{
    const body=new URLSearchParams();sel2.forEach(f=>body.append('files',f));
    const r=await fetch('/zip',{method:'POST',body});
    if(!r.ok)throw new Error('ZIP failed');
    const ct=(r.headers.get('content-type')||'').toLowerCase();
    if(!ct.includes('zip'))throw new Error('Unexpected response');
    const total=parseInt(r.headers.get('content-length')||'0',10);
    let blob;
    if(r.body&&r.body.getReader){
      const reader=r.body.getReader(),chunks=[];let received=0;
      while(true){
        const {done,value}=await reader.read();
        if(done)break;
        chunks.push(value);received+=value.length;
        if(total>0){setZipProgress(true,'Downloading ZIP...',Math.min(99,Math.round(received*100/total)));}
        else{setZipProgress(true,'Downloading ZIP...',null);}
      }
      setZipProgress(true,'ZIP ready',100);
      blob=new Blob(chunks,{type:'application/zip'});
    }else{
      setZipProgress(true,'Downloading ZIP...',null);
      blob=await r.blob();
      setZipProgress(true,'ZIP ready',100);
    }
    triggerBlobDownload(blob,'clicky.zip');
    toast('ZIP ready');
  }catch(e){
    setZipProgress(true,'ZIP download failed',0);
    toast('ZIP download failed; try selecting fewer files','#ef4444');
  }finally{
    setTimeout(()=>setZipProgress(false,'',0),1800);
    zipBusy=false;updateToolbar();
    paused=false;requeue();
  }
}

async function deleteSelected(){
  const s=selected();if(!s.length)return;
  if(!confirm('Delete '+s.length+' file(s)?'))return;
  const body=new URLSearchParams();s.forEach(f=>body.append('files',f));
  try{
    const r=await fetch('/delete',{method:'POST',body});
    const j=await r.json();toast('Deleted '+j.deleted+' file(s)');
  }catch(e){toast('Delete failed','#ef4444');}
  await load();
}
async function stopWifi(){
  if(!confirm('Stop WiFi and return to camera mode?'))return;
  toast('Restarting...','#6366f1');
  await fetch('/stop',{method:'POST'}).catch(()=>{});
}

/* ================= SD card usage ================= */
function fmtB(b){
  if(b>=1e9)return (b/1e9).toFixed(1)+' GB';
  if(b>=1e6)return (b/1e6).toFixed(0)+' MB';
  return (b/1e3).toFixed(0)+' KB';
}
async function loadInfo(){
  try{
    const r=await fetch('/info',{cache:'no-store'});
    const j=await r.json();
    if(!j.total)throw new Error('no card');
    const used=Math.min(j.used,j.total),pct=used*100/j.total;
    $('sd-pct').textContent=pct.toFixed(pct<10?1:0)+'% used \u00b7 '+fmtB(j.total-used)+' free';
    $('sd-nums').textContent=fmtB(used)+' / '+fmtB(j.total);
    $('sd-fill').style.width=pct+'%';
  }catch(e){
    $('sd-pct').textContent='Info unavailable';
    $('sd-nums').textContent='-- / --';
    $('sd-fill').style.width='0%';
  }
}

/* ================= video thumbnails: first frame of the AVI =================
   Only the first ~25 KB of each video is downloaded, then the request is cancelled. */
function setStripThumb(f){
  const d=V.sm&&V.sm.get(f);
  if(d&&thumbs[f]&&!d.querySelector('img')){d.innerHTML='';const im=document.createElement('img');im.src=thumbs[f];d.appendChild(im);}
}
function applyVThumb(f){
  const card=cardMap.get(f);
  const b=card&&card.querySelector('.box.vid');
  if(b&&!b.classList.contains('has')&&thumbs[f]){
    b.classList.add('has');b.dataset.done='1';
    const im=document.createElement('img');im.className='ok';im.src=thumbs[f];
    b.insertBefore(im,b.firstChild);
    if(vdur[f]>0){const sp=document.createElement('span');sp.className='vdur';sp.textContent=fmt(vdur[f]);b.appendChild(sp);}
  }
  setStripThumb(f);
}
async function videoThumb(box){
  box.dataset.done='1';
  const f=box.closest('.card').dataset.f;
  if(thumbs[f]){applyVThumb(f);return;}
  const c={frames:[],fps:20,total:0,got:0,dead:false,parsed:false,acc:new Uint8Array(0)};
  const ab=new AbortController();
  try{
    const r=await fetch(url(f),{signal:ab.signal});
    if(!r.ok||!r.body||!r.body.getReader)throw new Error('no stream');
    const rd=r.body.getReader();
    while(!c.frames.length){
      const {done,value}=await rd.read();
      if(done)break;
      feed(c,value);
    }
  }catch(e){}
  try{ab.abort();}catch(e){}
  if(!c.frames.length)return;
  try{
    const bmp=await createImageBitmap(c.frames[0]);
    const w=160,h=Math.max(1,Math.round(w*bmp.height/bmp.width));
    const cv=document.createElement('canvas');cv.width=w;cv.height=h;
    cv.getContext('2d').drawImage(bmp,0,0,w,h);bmp.close();
    thumbs[f]=cv.toDataURL('image/jpeg',0.7);
    vdur[f]=(c.total>0&&c.fps>0)?c.total/c.fps*1000:0;
    applyVThumb(f);
  }catch(e){}
}

/* ================= thumbnails (made in the browser from the full images) ================= */
function makeThumb(img,f){
  if(!f||thumbs[f]||!img.naturalWidth)return;
  try{
    const w=120,h=Math.max(1,Math.round(w*img.naturalHeight/img.naturalWidth));
    const c=document.createElement('canvas');c.width=w;c.height=h;
    c.getContext('2d').drawImage(img,0,0,w,h);
    thumbs[f]=c.toDataURL('image/jpeg',0.6);
    setStripThumb(f);
  }catch(e){}
}

/* ================= full-screen viewer ================= */
const V={open:false,i:0,s:1,tx:0,ty:0,nw:0,nh:0,loading:false,anim:false,pushed:false,vid:false,sm:null};
const viewer=$('viewer'),stage=$('stage'),pan=$('pan'),vimg=$('vimg'),vcan=$('vcan'),strip=$('strip'),vsel=$('vsel');

function apply(){pan.style.transform='translate('+V.tx+'px,'+V.ty+'px) scale('+V.s+')';}
function setTrans(ms){pan.style.transition=ms?('transform '+ms+'ms ease-out'):'none';}
function clampPan(){
  if(!V.nw||V.s<=1){if(V.s<=1){V.tx=0;V.ty=0;}return;}
  const W=stage.clientWidth,H=stage.clientHeight;
  const fit=Math.min(W/V.nw,H/V.nh);
  const mx=Math.max(0,(V.nw*fit*V.s-W)/2),my=Math.max(0,(V.nh*fit*V.s-H)/2);
  V.tx=clamp(V.tx,-mx,mx);V.ty=clamp(V.ty,-my,my);
}
function spin(show,msg,ring){
  $('vspin').style.display=show?'flex':'none';
  $('vring').style.display=(ring===false)?'none':'block';
  $('vmsg').textContent=msg||'';
}
function updSelBtn(){
  if(!V.open||!files[V.i])return;
  const on=sel.has(files[V.i]);
  vsel.classList.toggle('on',on);
  vsel.innerHTML=on?'&#10003; Selected':'Select';
}

function buildStrip(){
  strip.innerHTML='';V.sm=new Map();
  files.forEach((f,i)=>{
    const d=document.createElement('div');
    d.className='sit'+(isVideo(f)?' v':'');d.dataset.i=i;
    if(thumbs[f]){const im=document.createElement('img');im.src=thumbs[f];d.appendChild(im);}
    strip.appendChild(d);V.sm.set(f,d);
  });
}
function markStrip(){
  strip.querySelectorAll('.cur').forEach(e=>e.classList.remove('cur'));
  const d=V.sm&&V.sm.get(files[V.i]);
  if(d){d.classList.add('cur');strip.scrollTo({left:d.offsetLeft-strip.clientWidth/2+d.clientWidth/2,behavior:'smooth'});}
}
strip.addEventListener('click',e=>{const it=e.target.closest('.sit');if(it&&!V.anim&&+it.dataset.i!==V.i)showAt(+it.dataset.i);});

function openViewer(i){
  if(i<0||i>=files.length)return;
  V.open=true;viewer.classList.add('open');viewer.classList.remove('nochrome');
  document.body.style.overflow='hidden';
  history.pushState({v:1},'');V.pushed=true;     // phone Back button closes the viewer
  buildStrip();showAt(i);
}
function hideViewer(){
  stopVideo();
  V.open=false;viewer.classList.remove('open');viewer.style.background='#000';
  document.body.style.overflow='';
  vimg.removeAttribute('src');
  V.s=1;V.tx=V.ty=0;apply();
  pump();
}
function closeViewer(){if(V.pushed){V.pushed=false;history.back();}else hideViewer();}
window.addEventListener('popstate',()=>{if(V.open){V.pushed=false;hideViewer();}});

function showAt(n,keep){
  stopVideo();
  V.i=n;const f=files[n];
  if(!keep){V.s=1;V.tx=0;V.ty=0;setTrans(0);apply();}
  $('vcount').textContent=(n+1)+' / '+files.length;
  $('vname').textContent=base(f);
  updSelBtn();markStrip();
  V.nw=V.nh=0;
  if(isVideo(f)){
    V.vid=true;V.loading=false;
    vimg.style.display='none';vcan.style.display='block';$('vctl').style.display='flex';
    startVideo(f);
  }else{
    V.vid=false;V.loading=true;
    vcan.style.display='none';$('vctl').style.display='none';
    vimg.style.opacity=0;vimg.style.display='block';
    spin(true,'');
    vimg.src=url(f);
  }
}
vimg.onload=()=>{
  if(!V.open||V.vid)return;
  V.loading=false;spin(false);
  V.nw=vimg.naturalWidth;V.nh=vimg.naturalHeight;
  vimg.style.opacity=1;
  makeThumb(vimg,files[V.i]);
  fillThumbs();
};
vimg.onerror=()=>{
  if(!V.open||V.vid||!vimg.getAttribute('src'))return;
  V.loading=false;spin(true,'Could not load image',false);
};

/* load the neighbours' pictures one at a time: this fills the bottom strip AND pre-caches them for instant swiping */
let thumbBusy=false;
function fillThumbs(){
  if(!V.open||thumbBusy||V.loading||V.vid)return;
  for(let d=1;d<=6;d++){
    for(const j of [V.i+d,V.i-d]){
      const f=files[j];
      if(!f||isVideo(f)||thumbs[f]||failed.has(f))continue;
      thumbBusy=true;
      const im=new Image();
      im.onload=()=>{makeThumb(im,f);thumbBusy=false;fillThumbs();};
      im.onerror=()=>{failed.add(f);thumbBusy=false;fillThumbs();};
      im.src=url(f);
      return;
    }
  }
}

function snap(){
  setTrans(200);V.tx=0;V.ty=0;apply();
  viewer.style.background='#000';
}
function go(dir){
  const n=V.i+dir;
  if(n<0||n>=files.length||V.anim){snap();return;}
  V.anim=true;const W=stage.clientWidth;
  setTrans(180);V.tx=-dir*W;apply();
  setTimeout(()=>{
    setTrans(0);V.tx=dir*W;V.ty=0;V.s=1;apply();
    showAt(n,true);
    requestAnimationFrame(()=>requestAnimationFrame(()=>{
      setTrans(220);V.tx=0;apply();
      setTimeout(()=>{V.anim=false;},230);
    }));
  },185);
}

/* ---- gestures: swipe, pinch-zoom, pan, double-tap, tap to hide controls, swipe down to close ---- */
const ptrs=new Map();
let g={mode:null,sx:0,sy:0,stx:0,sty:0,moved:false,d0:1,s0:1,m0x:0,m0y:0,t0x:0,t0y:0,vx:0,lx:0,lt:0};
let lastTap=0,lastTX=0,lastTY=0,tapT=null;
function center(){const r=stage.getBoundingClientRect();return{x:r.left+r.width/2,y:r.top+r.height/2};}
function two(){const p=[...ptrs.values()];return{d:Math.hypot(p[0].x-p[1].x,p[0].y-p[1].y)||1,x:(p[0].x+p[1].x)/2,y:(p[0].y+p[1].y)/2};}

stage.addEventListener('pointerdown',e=>{
  if(e.target.closest('.nav')||V.anim)return;
  try{stage.setPointerCapture(e.pointerId);}catch(_){}
  ptrs.set(e.pointerId,{x:e.clientX,y:e.clientY});
  if(ptrs.size===1){
    g.sx=e.clientX;g.sy=e.clientY;g.stx=V.tx;g.sty=V.ty;g.moved=false;g.mode=null;
    g.vx=0;g.lx=e.clientX;g.lt=performance.now();
    setTrans(0);
  }else if(ptrs.size===2){
    const t=two(),c=center();
    g.mode='pinch';g.d0=t.d;g.s0=V.s;g.m0x=t.x-c.x;g.m0y=t.y-c.y;g.t0x=V.tx;g.t0y=V.ty;g.moved=true;
    setTrans(0);
  }
});
stage.addEventListener('pointermove',e=>{
  if(!ptrs.has(e.pointerId))return;
  ptrs.set(e.pointerId,{x:e.clientX,y:e.clientY});
  if(g.mode==='pinch'&&ptrs.size>=2){
    const t=two(),c=center();
    const s1=clamp(g.s0*t.d/g.d0,0.7,6),k=s1/g.s0;
    V.s=s1;
    V.tx=(t.x-c.x)-(g.m0x-g.t0x)*k;
    V.ty=(t.y-c.y)-(g.m0y-g.t0y)*k;
    if(s1>=1)clampPan();
    apply();return;
  }
  if(ptrs.size!==1||g.mode==='lock')return;
  const dx=e.clientX-g.sx,dy=e.clientY-g.sy;
  if(!g.mode){
    if(Math.hypot(dx,dy)<8)return;
    g.moved=true;
    g.mode=V.s>1.02?'pan':(Math.abs(dx)>Math.abs(dy)?'swipe':'dismiss');
  }
  const now=performance.now();g.vx=(e.clientX-g.lx)/Math.max(1,now-g.lt);g.lx=e.clientX;g.lt=now;
  if(g.mode==='pan'){V.tx=g.stx+dx;V.ty=g.sty+dy;clampPan();}
  else if(g.mode==='swipe'){V.tx=dx;V.ty=0;}
  else{V.tx=0;V.ty=dy;viewer.style.background='rgba(0,0,0,'+(1-Math.min(1,Math.abs(dy)/400)*0.75)+')';}
  apply();
});
function endPtr(e){
  if(!ptrs.has(e.pointerId))return;
  ptrs.delete(e.pointerId);
  if(ptrs.size>0){                                   // one finger of a pinch was lifted
    const p=[...ptrs.values()][0];
    g.sx=p.x;g.sy=p.y;g.stx=V.tx;g.sty=V.ty;
    g.mode=V.s>1.02?'pan':'lock';
    if(V.s<1){setTrans(200);V.s=1;V.tx=V.ty=0;apply();}
    return;
  }
  const mode=g.mode,W=stage.clientWidth;
  g.mode=null;
  if(e.type==='pointercancel'){snap();return;}
  if(mode==='pinch'||mode==='lock'){
    setTrans(200);
    if(V.s<1){V.s=1;V.tx=V.ty=0;}else clampPan();
    apply();
  }else if(mode==='swipe'){
    if((V.tx<-W*0.2||(g.vx<-0.5&&V.tx<-20))&&V.i<files.length-1)go(1);
    else if((V.tx>W*0.2||(g.vx>0.5&&V.tx>20))&&V.i>0)go(-1);
    else snap();
  }else if(mode==='dismiss'){
    if(Math.abs(V.ty)>120)closeViewer();else snap();
  }else if(mode==='pan'){
    /* stays where it is */
  }else if(!g.moved){
    onTap(e.clientX,e.clientY);
  }
}
stage.addEventListener('pointerup',endPtr);
stage.addEventListener('pointercancel',endPtr);

function onTap(x,y){
  const now=Date.now();
  if(now-lastTap<300&&Math.hypot(x-lastTX,y-lastTY)<40){clearTimeout(tapT);lastTap=0;dblZoom(x,y);return;}
  lastTap=now;lastTX=x;lastTY=y;
  tapT=setTimeout(()=>viewer.classList.toggle('nochrome'),300);
}
function dblZoom(x,y){
  setTrans(250);
  const s0=V.s;
  if(s0>1.05){V.s=1;V.tx=V.ty=0;}
  else{
    const c=center(),fx=x-c.x,fy=y-c.y,s1=2.5;
    V.tx=fx-(fx-V.tx)*s1/s0;V.ty=fy-(fy-V.ty)*s1/s0;V.s=s1;clampPan();
  }
  apply();
}
stage.addEventListener('wheel',e=>{
  e.preventDefault();
  const c=center(),fx=e.clientX-c.x,fy=e.clientY-c.y;
  const s0=V.s,s1=clamp(s0*(e.deltaY<0?1.2:1/1.2),1,6);
  if(s1===s0)return;
  const k=s1/s0;V.tx=fx-(fx-V.tx)*k;V.ty=fy-(fy-V.ty)*k;V.s=s1;
  clampPan();setTrans(0);apply();
},{passive:false});
document.addEventListener('keydown',e=>{
  if(!V.open)return;
  if(e.key==='ArrowRight')go(1);
  else if(e.key==='ArrowLeft')go(-1);
  else if(e.key==='Escape')closeViewer();
});

$('vclose').onclick=closeViewer;
$('vprev').onclick=()=>go(-1);
$('vnext').onclick=()=>go(1);
vsel.onclick=()=>toggleSel(files[V.i]);
$('vdl').onclick=()=>downloadOne(files[V.i]);
$('vdel').onclick=async()=>{
  const f=files[V.i];
  if(!confirm('Delete '+base(f)+'?'))return;
  stopVideo();
  const body=new URLSearchParams();body.append('files',f);
  try{
    const r=await fetch('/delete',{method:'POST',body});
    const j=await r.json();
    if(!j.deleted){toast('Delete failed','#ef4444');return;}
  }catch(e){toast('Delete failed','#ef4444');return;}
  files=files.filter(x=>x!==f);sel.delete(f);delete thumbs[f];
  render();toast('Deleted');loadInfo();
  if(!files.length){closeViewer();return;}
  buildStrip();showAt(Math.min(V.i,files.length-1));
};

/* ================= AVI (MJPEG) player =================
   The browser cannot play .avi, but the video is just a list of JPEG frames. We read the file as it streams in,
   cut the JPEGs out of the AVI chunks and draw them on a canvas at the recorded frame rate.
   Playback starts once about 1 s is buffered and re-buffers automatically if WiFi is slower than the video. */
const VP={c:null};
const tag=(a,p)=>String.fromCharCode(a[p],a[p+1],a[p+2],a[p+3]);
const fmt=ms=>{const s=Math.max(0,Math.floor(ms/1000));return Math.floor(s/60)+':'+String(s%60).padStart(2,'0');};
function setPlayIcon(){const c=VP.c;$('vplay').innerHTML=(c&&c.want&&!c.ended)?'&#10074;&#10074;':'&#9654;';}

function stopVideo(){
  const c=VP.c;if(!c)return;
  VP.c=null;cancelAnimationFrame(c.raf);
  try{c.ab.abort();}catch(e){}
  c.frames=[];
}
function startVideo(f){
  stopVideo();
  const c={ab:new AbortController(),frames:[],fps:20,total:0,done:false,pos:0,last:null,want:true,buf:true,shown:-1,dec:false,
           got:0,size:0,ended:false,parsed:false,dead:false,err:false,seeking:false,acc:new Uint8Array(0),lastUi:0,raf:0};
  VP.c=c;setPlayIcon();
  spin(true,'Loading video...');
  $('vseek').value=0;$('vtime').textContent='0:00 / 0:00';
  c.raf=requestAnimationFrame(vidLoop);
  fetch(url(f),{signal:c.ab.signal}).then(async r=>{
    if(!r.ok)throw new Error('http');
    c.size=parseInt(r.headers.get('content-length')||'0',10);
    if(r.body&&r.body.getReader){
      const rd=r.body.getReader();
      for(;;){const {done,value}=await rd.read();if(done)break;feed(c,value);}
    }else{feed(c,new Uint8Array(await r.arrayBuffer()));}
    c.done=true;
  }).catch(()=>{
    if(VP.c!==c)return;
    if(c.frames.length){c.done=true;}
    else{c.err=true;cancelAnimationFrame(c.raf);spin(true,'Could not load video',false);}
  });
}
function feed(c,chunk){
  if(c.dead)return;
  c.got+=chunk.length;
  let a=chunk;
  if(c.acc.length){a=new Uint8Array(c.acc.length+chunk.length);a.set(c.acc);a.set(chunk,c.acc.length);}
  let p=0;
  if(!c.parsed){
    if(a.length<512){c.acc=a;return;}
    const dv0=new DataView(a.buffer,a.byteOffset,a.byteLength);
    if(tag(a,24)==='avih'){
      const us=dv0.getUint32(32,true);
      if(us>0)c.fps=clamp(1e6/us,1,60);
      c.total=dv0.getUint32(48,true);
    }
    let m=-1;
    for(let i=0;i<500;i++){if(a[i]===109&&a[i+1]===111&&a[i+2]===118&&a[i+3]===105){m=i;break;}}   // "movi"
    p=m>=0?m+4:224;
    c.parsed=true;
  }
  const dv=new DataView(a.buffer,a.byteOffset,a.byteLength);
  while(p+8<=a.length){
    const id=tag(a,p),sz=dv.getUint32(p+4,true);
    if(!/^[0-9A-Za-z ]{4}$/.test(id)||sz>2000000){c.dead=true;break;}      // lost sync / damaged file: keep what we have
    const need=8+sz+(sz&1);
    if(p+need>a.length)break;                                               // rest of this frame not here yet
    if(id==='00dc'||id==='00db')c.frames.push(new Blob([a.subarray(p+8,p+8+sz)],{type:'image/jpeg'}));
    p+=need;
  }
  c.acc=c.dead?new Uint8Array(0):(p<a.length?a.slice(p):new Uint8Array(0));
}
function drawFrame(c,idx){
  if(c.dec)return;
  c.dec=true;
  createImageBitmap(c.frames[idx]).then(bmp=>{
    if(VP.c!==c){bmp.close();return;}
    if(vcan.width!==bmp.width||vcan.height!==bmp.height){vcan.width=bmp.width;vcan.height=bmp.height;}
    V.nw=bmp.width;V.nh=bmp.height;
    vcan.getContext('2d').drawImage(bmp,0,0);
    bmp.close();c.shown=idx;c.dec=false;
  }).catch(()=>{c.shown=idx;c.dec=false;});
}
function vidLoop(ts){
  const c=VP.c;if(!c||c.err)return;
  c.raf=requestAnimationFrame(vidLoop);
  const n=c.frames.length;
  if(n){
    const maxT=(n-1)*1000/c.fps;
    if(c.want){
      const dt=c.last==null?0:Math.min(100,ts-c.last);c.last=ts;
      const ahead=maxT-c.pos;
      if(c.buf){if(ahead>1000||c.done)c.buf=false;}
      else if(ahead<=0&&!c.done)c.buf=true;
      if(!c.buf){
        c.pos+=dt;
        if(c.pos>=maxT){c.pos=maxT;if(c.done){c.want=false;c.ended=true;setPlayIcon();}}
      }
    }else c.last=null;
    const idx=Math.min(n-1,Math.floor(c.pos*c.fps/1000));
    if(idx!==c.shown)drawFrame(c,idx);
  }
  if(ts-c.lastUi>200){
    c.lastUi=ts;
    const dur=Math.max(c.total,n)*1000/c.fps;
    if(!c.seeking&&dur>0)$('vseek').value=Math.round(Math.min(1,c.pos/dur)*1000);
    $('vtime').textContent=fmt(c.pos)+' / '+fmt(dur);
    if(c.buf&&c.want){
      const pct=c.size?Math.round(c.got*100/c.size):0;
      spin(true,c.done?'':'Buffering '+(c.size?pct+'%':'...'));
    }else spin(false);
  }
}
$('vplay').onclick=()=>{
  const c=VP.c;if(!c)return;
  if(c.ended){c.pos=0;c.ended=false;c.want=true;}else c.want=!c.want;
  setPlayIcon();
};
$('vseek').addEventListener('input',e=>{
  const c=VP.c;if(!c)return;
  c.seeking=true;
  const n=c.frames.length;if(!n)return;
  const dur=Math.max(c.total,n)*1000/c.fps;
  c.pos=Math.min(e.target.value/1000*dur,(n-1)*1000/c.fps);
  c.ended=false;
});
$('vseek').addEventListener('change',()=>{if(VP.c)VP.c.seeking=false;});

load();
</script>
</body>
</html>
)rawhtml";
