#pragma once
const char HTML_P4[] PROGMEM = R"rawpart4(
<nav class="mobile-nav"><button class="active" onclick="mobilePage('home',this)"><span>⌂</span>Home</button><button onclick="mobilePage('arcade',this)"><span>✦</span>Arcade</button><button onclick="mobilePage('studio',this)"><span>◇</span>Studio</button><button onclick="mobilePage('tools',this)"><span>⌘</span>Tools</button><button onclick="mobilePage('settings',this)"><span>⚙</span>Settings</button></nav>
<script>
let lastPetEvolution=null;
const pageNames={home:"Dashboard",arcade:"Pocket Arcade",studio:"Creative Studio",tools:"System Tools",system:"System Monitor",timer:"Pomodoro Timer",notification:"Notifications",pet:"Digital Pet",snake:"Snake Game",shooter:"Space Shooter",audio:"Audio Visualizer",pixelart:"Pixel Art Board",qr:"QR Generator",wifi:"WiFi Scanner",terminal:"Mini Terminal",settings:"Settings"};
const modeMap={home:"home",arcade:"home",studio:"home",tools:"home",settings:"home",terminal:"system",system:"system",timer:"timer",notification:"notification",pet:"pet",snake:"snake",shooter:"shooter",audio:"equalizer",pixelart:"pixelart",qr:"qr",wifi:"scanner"};
function showPage(id,element){
  const target=document.getElementById(id);if(!target)return;
  if(id!=="audio"&&micActive)stopMic();
  document.querySelectorAll(".panel").forEach(p=>p.classList.remove("active"));target.classList.add("active");
  document.getElementById("pageTitle").innerText=pageNames[id]||id;
  document.querySelectorAll(".nav-item").forEach(n=>n.classList.remove("active"));
  if(element&&element.classList.contains("nav-item"))element.classList.add("active");
  const groupFor={pet:"arcade",snake:"arcade",shooter:"arcade",pixelart:"studio",qr:"studio",audio:"studio",wifi:"tools",terminal:"tools",system:"tools",notification:"home",timer:"home"};
  const activeGroup=groupFor[id]||id;document.querySelectorAll(".mobile-nav button").forEach(b=>b.classList.remove("active"));
  document.querySelectorAll(".mobile-nav button").forEach(b=>{if(b.getAttribute("onclick").includes("'"+activeGroup+"'"))b.classList.add("active");});
  api('/api/mode?name='+(modeMap[id]||"home"));
}
function mobilePage(id,element){showPage(id);document.querySelectorAll(".mobile-nav button").forEach(b=>b.classList.remove("active"));element.classList.add("active");}
async function api(path){
  try{const r=await fetch(path,{cache:"no-store"});if(!r.ok)throw Error("fail");return await r.json();}
  catch(e){console.error(e);return null;}
}
async function refresh(){
  const d=await api("/api/state");if(!d)return;
  cpuHome.innerText=d.cpu+" MHz";heapHome.innerText=d.heap+" KB";clientsHome.innerText=d.clients;uptimeHome.innerText=d.uptime;
  cpuSystem.innerText=d.cpu+" MHz";heapSystem.innerText=d.heap+" KB";flashSystem.innerText=d.flash+" MB";clientsSystem.innerText=d.clients;
  timerDisplay.innerText=d.timerRemaining;
  timerStatus.innerText=d.timerFinished?"SESSION COMPLETE":d.timerRunning?"FOCUS IN PROGRESS":"READY / PAUSED";
  happy.innerText=d.happy+"%";energy.innerText=d.energy+"%";full.innerText=(100-d.hunger)+"%";
  happyBar.style.width=d.happy+"%";energyBar.style.width=d.energy+"%";fullBar.style.width=(100-d.hunger)+"%";
  mood.innerText=d.mood;petAction.innerText=petActionLabel(d.petAction,d.mood);
  const petStage=document.getElementById('petStage');
  if(petStage){
    const moodClass=String(d.mood||'happy').toLowerCase();
    const actionClass=String(d.petAction||'idle').toLowerCase();
    const stage=String(d.petEvolution||'baby').toLowerCase();
    const changed=lastPetEvolution!==null && lastPetEvolution!==stage;
    petStage.className='pet-stage evo-'+stage+' mood-'+moodClass+' action-'+actionClass+(changed?' evolving':'');
    if(changed)window.setTimeout(()=>petStage.classList.remove('evolving'),2600);
    lastPetEvolution=stage;
    const fx=document.getElementById('petFx');
    if(fx)fx.innerText=actionClass==='sleep'?'Zz':actionClass==='feed'?'♥':actionClass==='play'?'✦':actionClass==='levelup'?'✧':moodClass==='bored'?'…':'♡';
  }
  const level=document.getElementById('petLevel'),xpText=document.getElementById('petXpText'),xpBar=document.getElementById('petXpBar');
  if(level)level.innerText='LEVEL '+(d.petLevel||1)+' · '+String(d.petEvolutionName||'BABY');
  const evolution=document.getElementById('petEvolution');if(evolution)evolution.innerText=d.petEvolutionName||'BABY';
  const evolutionHint=document.getElementById('petEvolutionHint');if(evolutionHint)evolutionHint.innerText=(d.petNextEvolutionLevel?('Next evolution: '+(d.petEvolution==='baby'?'TEEN':'ADULT')+' at Level '+d.petNextEvolutionLevel+' · '+(d.petXPToEvolution||0)+' XP to go'):'MAX EVOLUTION REACHED');
  if(xpText)xpText.innerText=(d.petXP||0)+' / '+(d.petXPNext||100)+' XP';
  if(xpBar)xpBar.style.width=Math.min(100,((d.petXP||0)/(d.petXPNext||100))*100)+'%';
  snakeScore.innerText=d.snakeScore;snakeBest.innerText=d.snakeBest;snakeBestHome.innerText=d.snakeBest;
  snakeState.innerText=d.snakeOver?"Game over — start a new game.":d.snakeRunning?"Playing now":"Ready / paused";
  shooterScore.innerText=d.shooterScore;shooterBest.innerText=d.shooterBest;shooterBestHome.innerText=d.shooterBest;
  shooterState.innerText=d.shooterOver?"Ship destroyed — restart!":d.shooterRunning?"Defend the galaxy!":"Ready for launch.";
  if(typeof d.audioLevel==="number"&&!micActive){
    const s=document.getElementById('audioSlider');
    if(document.activeElement!==s){s.value=d.audioLevel;updateAudioUI(d.audioLevel);}
  }
  document.getElementById('themeStatus').innerText="Current theme: "+d.theme;
  document.getElementById('transitionStatus').innerText="Current: "+(d.transition?"ON":"OFF");
  if(document.body.dataset.theme!==d.theme)document.body.dataset.theme=d.theme;
}
async function timerAction(a){await api("/api/timer?action="+a);refresh();}
async function setMode(m){await api("/api/timer?mode="+m);refresh();}
async function sendNotification(){const v=notificationInput.value.trim();if(!v)return;await fetch("/api/notify?text="+encodeURIComponent(v));notificationResult.innerText="✓ "+v;notificationInput.value="";}
async function clearNotification(){await api("/api/notify?clear=1");notificationResult.innerText="Notifications cleared.";}
async function scanWifi(){
  wifiResults.innerText="Scanning nearby networks...";wifiList.innerHTML="";
  const d=await api("/api/scan");
  if(!d||!d.networks){wifiResults.innerText="Scan failed.";return;}
  if(d.error){wifiResults.innerText="Scan error: "+d.error;return;}
  if(d.networks.length===0){wifiResults.innerText="No networks found.";return;}
  d.networks.sort((a,b)=>b.rssi-a.rssi);
  wifiResults.innerText="Found "+d.networks.length+" networks. Tap any network to show signal on OLED.";
  let html="";
  for(const n of d.networks){
    const s=n.ssid.replace(/&/g,"&amp;").replace(/</g,"&lt;").replace(/>/g,"&gt;").replace(/"/g,"&quot;");
    html+='<div class="network" data-ssid="'+s+'" data-rssi="'+n.rssi+'"><div style="display:flex;justify-content:space-between;align-items:center;gap:10px"><div style="flex:1;min-width:0"><div style="font-weight:600;overflow:hidden;text-overflow:ellipsis;white-space:nowrap">'+(s||"(hidden)")+'</div><div style="font-size:10px;color:var(--muted);margin-top:3px">'+n.rssi+' dBm · '+n.enc+' · ch'+n.ch+'</div></div>'+signalBarsHtml(n.rssi)+'</div></div>';
  }
  wifiList.innerHTML=html;
}
function signalBarsHtml(rssi){
  const n=rssi>-60?4:rssi>-70?3:rssi>-80?2:rssi>-90?1:0;
  const hs=[6,10,14,18];
  let h='<div style="display:flex;align-items:flex-end;gap:2px;height:20px">';
  for(let i=0;i<4;i++){const c=i<n?"var(--green)":"#2a3d52";h+='<div style="width:4px;height:'+hs[i]+'px;background:'+c+';border-radius:2px"></div>';}
  h+='</div>';return h;
}
document.addEventListener('click',e=>{
  const div=e.target.closest('.network');if(!div)return;
  api('/api/showwifi?ssid='+encodeURIComponent(div.dataset.ssid)+'&rssi='+div.dataset.rssi);
});
async function runCommand(){const c=terminalInput.value.trim();if(!c)return;const d=await api("/api/terminal?cmd="+encodeURIComponent(c));terminalOutput.innerText=d?d.output:"Command failed.";terminalInput.value="";}
async function screenControl(s){await api("/api/display?state="+s);}
async function setBrightness(v){await api("/api/display?brightness="+v);}
async function syncClock(){const now=new Date();const p=new URLSearchParams({time:now.toLocaleTimeString("en-GB"),date:now.toLocaleDateString("en-GB")});await api("/api/clock?"+p.toString());}
function petActionLabel(action,mood){
  const labels={idle:'Your buddy is hanging out with you.',feed:'Yum! Thanks for the snack.',play:'That was fun! Let’s play again.',sleep:'Shhh… your buddy is resting.',pet:'Your buddy feels loved.',levelup:'LEVEL UP! Your buddy grew stronger.'};
  return labels[action]||('Feeling '+String(mood||'happy').toLowerCase()+'.');
}
async function pet(a){
  const result=await api('/api/pet?action='+encodeURIComponent(a));
  if(result&&result.ok===false&&a==='play')document.getElementById('petAction').innerText='Your buddy is too tired. Let it rest first.';
  await refresh();
}
async function game(n,c){await api("/api/game?name="+n+"&cmd="+c);refresh();}
async function holdStart(d){await api("/api/game?name=shooter&cmd="+d);}
function bindHold(id,dir){const el=document.getElementById(id);let t=null;const s=e=>{e.preventDefault();holdStart(dir);t=setInterval(()=>holdStart(dir),115);};const p=()=>{if(t){clearInterval(t);t=null;}};el.addEventListener("pointerdown",s);["pointerup","pointerleave","pointercancel"].forEach(ev=>el.addEventListener(ev,p));}
bindHold("leftBtn","left");bindHold("rightBtn","right");bindHold("fireBtn","fire");
const pixelState=new Uint8Array(512);
const gridEl=document.getElementById('pixelGrid');
for(let i=0;i<512;i++){const cell=document.createElement('div');cell.className='pixel-cell';cell.addEventListener('click',()=>{pixelState[i]^=1;cell.classList.toggle('on',pixelState[i]===1);});gridEl.appendChild(cell);}
function pixelArrayToHex(){let hex='';for(let b=0;b<64;b++){let byte=0;for(let bit=0;bit<8;bit++){if(pixelState[b*8+bit])byte|=(1<<bit);}hex+=byte.toString(16).padStart(2,'0');}return hex;}
async function sendPixelArt(){await api('/api/pixelart?data='+pixelArrayToHex());}
async function loadPixelArt(){const d=await api('/api/pixelart');if(!d||!d.data)return;const hx=d.data;for(let i=0;i<512;i++){const b=parseInt(hx.substr(Math.floor(i/8)*2,2),16);pixelState[i]=(b>>(i%8))&1;}document.querySelectorAll('.pixel-cell').forEach((c,i)=>c.classList.toggle('on',pixelState[i]===1));}
function clearPixelArt(){pixelState.fill(0);document.querySelectorAll('.pixel-cell').forEach(c=>c.classList.remove('on'));}
async function generateQR(){
  const text=document.getElementById('qrInput').value.trim();if(!text)return;
  const d=await api('/api/qr?text='+encodeURIComponent(text));
  if(!d||!d.ok){qrResult.innerText=(d&&d.error)?d.error:'Failed to generate QR.';return;}
  qrResult.innerText='✓ QR generated ('+d.size+'×'+d.size+' modules) — now showing on OLED';
  const prev=document.getElementById('qrPreview');prev.innerHTML='';
  const size=d.size,cell=Math.max(2,Math.floor(200/size));
  const cv=document.createElement('canvas');cv.width=size*cell;cv.height=size*cell;
  const ctx=cv.getContext('2d');ctx.fillStyle='#fff';ctx.fillRect(0,0,cv.width,cv.height);ctx.fillStyle='#000';
  for(let y=0;y<size;y++)for(let x=0;x<size;x++)if(d.grid[y][x]==='1')ctx.fillRect(x*cell,y*cell,cell,cell);
  prev.appendChild(cv);
}
let micActive=false,micStream=null,micCtx=null,micAnalyser=null,micData=null,micLast=0;
function updateAudioUI(v){document.getElementById('audioLevelDisplay').innerText=v+'%';}
let audioSendTimer=null;
function sendAudio(v){
  v=Math.max(0,Math.min(100,Math.round(v)));
  if(audioSendTimer)clearTimeout(audioSendTimer);
  audioSendTimer=setTimeout(()=>{api('/api/audio?level='+v);},50);
}
async function startMic(){
  try{
    micStream=await navigator.mediaDevices.getUserMedia({audio:{echoCancellation:false,noiseSuppression:false,autoGainControl:false}});
    micCtx=new (window.AudioContext||window.webkitAudioContext)();
    micAnalyser=micCtx.createAnalyser();
    micAnalyser.fftSize=256;
    micAnalyser.smoothingTimeConstant=0.5;
    const src=micCtx.createMediaStreamSource(micStream);
    src.connect(micAnalyser);
    micData=new Uint8Array(micAnalyser.frequencyBinCount);
    micActive=true;
    document.getElementById('micStatus').innerText='🎤 Microphone active — audio level is being sent to the OLED.';
    document.getElementById('micStatus').style.color='var(--green)';
    requestAnimationFrame(micTick);
  }catch(e){
    micActive=false;
    document.getElementById('micStatus').innerText='⚠ Microphone unavailable ('+e.message+'). Use the slider instead.';
    document.getElementById('micStatus').style.color='var(--red)';
  }
}
function stopMic(){
  micActive=false;
  if(micStream){micStream.getTracks().forEach(t=>t.stop());micStream=null;}
  if(micCtx){micCtx.close();micCtx=null;}
  document.getElementById('micStatus').innerText='Microphone stopped. Use the slider or press Start again.';
  document.getElementById('micStatus').style.color='';
}
function micTick(){
  if(!micActive)return;
  const now=Date.now();
  if(now-micLast>140){
    micLast=now;
    micAnalyser.getByteFrequencyData(micData);
    let sum=0,max=0;
    for(let i=0;i<micData.length;i++){sum+=micData[i];if(micData[i]>max)max=micData[i];}
    const avg=sum/micData.length;
    const level=Math.min(100,Math.round((avg*0.7+max*0.3)/255*180));
    document.getElementById('audioSlider').value=level;
    updateAudioUI(level);
    api('/api/audio?level='+level);
  }
  requestAnimationFrame(micTick);
}
async function setTheme(mode){localStorage.setItem('theme',mode);document.body.dataset.theme=mode;await api('/api/theme?mode='+mode);}
async function setTransition(state){await api('/api/transition?state='+state);}
window.addEventListener('load',async()=>{
  const saved=localStorage.getItem('theme')||'dark';
  document.body.dataset.theme=saved;
  api('/api/mode?name=home');
  refresh();
});
setInterval(refresh,700);
</script>
</body>
</html>)rawpart4";

