static const char OTA_PAGE[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>CLICKY — Firmware Update</title>
<style>
  *{box-sizing:border-box;margin:0;padding:0}
  body{font-family:system-ui,sans-serif;background:#111;color:#eee;
       display:flex;flex-direction:column;align-items:center;
       justify-content:center;min-height:100vh;padding:24px}
  .card{background:#1e1e1e;border-radius:16px;padding:32px;width:100%;max-width:400px;text-align:center}
  h1{font-size:1.2rem;margin-bottom:4px;color:#fff}
  .sub{font-size:.8rem;color:#666;margin-bottom:24px}
  .drop{border:2px dashed #374151;border-radius:12px;padding:32px 16px;
        cursor:pointer;transition:border-color .2s;margin-bottom:16px}
  .drop:hover,.drop.over{border-color:#6366f1}
  .drop input{display:none}
  .drop-icon{font-size:2rem;margin-bottom:8px}
  .drop-label{font-size:.85rem;color:#9ca3af}
  .fname{font-size:.8rem;color:#6366f1;margin-top:6px;min-height:18px}
  button{width:100%;padding:12px;border:none;border-radius:10px;
         background:#6366f1;color:#fff;font-size:.95rem;font-weight:600;
         cursor:pointer;transition:opacity .2s}
  button:disabled{opacity:.4;cursor:not-allowed}
  .bar-wrap{background:#374151;border-radius:8px;height:8px;overflow:hidden;margin-top:16px;display:none}
  .bar{height:100%;background:#6366f1;width:0%;transition:width .2s}
  .status{margin-top:12px;font-size:.85rem;color:#9ca3af;min-height:20px}
  .ok{color:#22c55e}.err{color:#ef4444}
</style>
</head>
<body>
<div class="card">
  <h1>Firmware Update</h1>
  <p class="sub">CLICKY — OTA</p>
  <div class="drop" id="drop" onclick="document.getElementById('fw').click()">
    <div class="drop-icon">📦</div>
    <div class="drop-label">Click or drag a .bin file here</div>
    <div class="fname" id="fname"></div>
    <input type="file" id="fw" accept=".bin">
  </div>
  <button id="btn" disabled onclick="upload()">Flash firmware</button>
  <div class="bar-wrap" id="bar-wrap"><div class="bar" id="bar"></div></div>
  <div class="status" id="status"></div>
</div>
<script>
const drop=document.getElementById('drop');
const fw=document.getElementById('fw');
const btn=document.getElementById('btn');
drop.addEventListener('dragover',e=>{e.preventDefault();drop.classList.add('over')});
drop.addEventListener('dragleave',()=>drop.classList.remove('over'));
drop.addEventListener('drop',e=>{e.preventDefault();drop.classList.remove('over');if(e.dataTransfer.files[0]){fw.files=e.dataTransfer.files;onFile();}});
fw.addEventListener('change',onFile);
function onFile(){if(!fw.files[0])return;document.getElementById('fname').textContent=fw.files[0].name;btn.disabled=false;}
function upload(){
  const file=fw.files[0];if(!file)return;
  btn.disabled=true;
  const wrap=document.getElementById('bar-wrap');
  const bar=document.getElementById('bar');
  const st=document.getElementById('status');
  wrap.style.display='block';st.textContent='Uploading...';
  const xhr=new XMLHttpRequest();
  xhr.upload.onprogress=e=>{if(e.lengthComputable){const p=Math.round(e.loaded/e.total*100);bar.style.width=p+'%';st.textContent='Uploading: '+p+'%';}};
  xhr.onload=()=>{if(xhr.status===200){st.innerHTML='<span class="ok">✓ Done — board is restarting</span>';}else{st.innerHTML='<span class="err">✗ Upload failed ('+xhr.status+')</span>';btn.disabled=false;}};
  xhr.onerror=()=>{st.innerHTML='<span class="err">✗ Network error</span>';btn.disabled=false;};
  const fd=new FormData();fd.append('firmware',file);
  xhr.open('POST','/update');xhr.send(fd);
}
</script>
</body>
</html>
)rawhtml";
