#pragma once
const char HTML_P1[] PROGMEM = R"rawpart1(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover">
<meta name="theme-color" content="#080d19">
<title>Keychain OS V3 Pro</title>
<style>
:root{--bg:#080d19;--panel:#111c30;--panel2:#17253c;--cyan:#37dfff;--purple:#a78bfa;--green:#4adea1;--red:#fb7185;--text:#edf5ff;--muted:#8ca2c0;--border:rgba(150,190,255,.12);--bg-grad1:#14284b;--bg-grad2:#20123d;--card-a:#15243b;--card-b:#101a2c;--side-bg:rgba(8,13,25,.85);--hero-a:#142b49;--hero-b:#15182e;}
*{box-sizing:border-box;margin:0;padding:0}
body{background:radial-gradient(ellipse at 10% 0%,var(--bg-grad1) 0%,transparent 40%),radial-gradient(ellipse at 100% 30%,var(--bg-grad2) 0%,transparent 35%),var(--bg);color:var(--text);font-family:Inter,system-ui,sans-serif;min-height:100vh;transition:background .3s;}
body[data-theme="light"]{--bg:#eef3f9;--panel:#ffffff;--panel2:#f4f8fd;--cyan:#0891b2;--purple:#7c3aed;--green:#059669;--red:#dc2626;--text:#0f172a;--muted:#64748b;--border:rgba(15,23,42,.12);--bg-grad1:#dbeafe;--bg-grad2:#ede9fe;--card-a:#ffffff;--card-b:#f1f5f9;--side-bg:rgba(255,255,255,.92);--hero-a:#e0f2fe;--hero-b:#ede9fe;}
button,input{font:inherit}button{cursor:pointer}
.app{display:flex;min-height:100vh}
.sidebar{width:245px;padding:25px 16px;border-right:1px solid var(--border);background:var(--side-bg);position:fixed;inset:0 auto 0 0;z-index:5;backdrop-filter:blur(20px);overflow-y:auto;}
.brand{display:flex;align-items:center;gap:12px;padding:4px 8px 30px}
.brand-icon{width:43px;height:43px;border-radius:14px;display:grid;place-items:center;color:var(--cyan);background:#132c49;font-size:22px;box-shadow:0 0 25px #37dfff22;}
body[data-theme="light"] .brand-icon{background:#e0f2fe;box-shadow:0 0 25px #0891b240;}
.brand h2{font-size:16px;letter-spacing:1px}
.brand small{color:var(--muted);font-size:10px;letter-spacing:2px}
.nav-label{color:#627894;font-size:10px;letter-spacing:2px;padding:12px 12px}
body[data-theme="light"] .nav-label{color:#94a3b8;}
.nav-item{display:flex;align-items:center;gap:13px;padding:13px 14px;margin-bottom:5px;color:var(--muted);border-radius:12px;transition:.2s;cursor:pointer;font-size:13px;}
.nav-item:hover,.nav-item.active{color:var(--cyan);background:#17304a}
body[data-theme="light"] .nav-item:hover,body[data-theme="light"] .nav-item.active{background:#e0f2fe;}
.nav-icon{width:22px;text-align:center;font-size:18px}
.connection{position:absolute;bottom:24px;left:18px;right:18px;background:var(--panel);border:1px solid var(--border);border-radius:14px;padding:14px;font-size:12px;}
.dot{display:inline-block;height:8px;width:8px;border-radius:50%;background:var(--green);margin-right:7px;box-shadow:0 0 12px var(--green);}
.main{margin-left:245px;width:calc(100% - 245px);padding:28px 35px 50px;max-width:1500px}
.topbar{display:flex;justify-content:space-between;align-items:center;margin-bottom:27px;gap:15px}
.topbar h1{font-size:clamp(22px,3vw,30px);letter-spacing:-.7px}
.topbar p{font-size:12px;color:var(--muted);margin-top:6px}
.status{background:#10362d;border:1px solid #23684f;color:var(--green);border-radius:30px;padding:9px 14px;font-size:11px;}
body[data-theme="light"] .status{background:#dcfce7;border-color:#86efac;}
.hero{padding:28px;border:1px solid var(--border);border-radius:23px;background:radial-gradient(circle at 90% 20%,#1b5271 0%,transparent 35%),linear-gradient(120deg,var(--hero-a),var(--hero-b));margin-bottom:25px;position:relative;overflow:hidden;}
.hero:after{content:"◈";position:absolute;right:35px;top:0;font-size:130px;color:#37dfff15}
body[data-theme="light"] .hero:after{color:#0891b220;}
.hero small{color:var(--cyan);letter-spacing:3px;font-size:10px}
.hero h2{font-size:clamp(24px,4vw,34px);margin:12px 0}
.hero p{color:#a5bad4;font-size:13px}
body[data-theme="light"] .hero p{color:#475569;}
.hero .ip{margin-top:18px;display:inline-block;padding:8px 13px;background:#07152588;border-radius:9px;color:var(--cyan);font-size:12px;}
body[data-theme="light"] .hero .ip{background:rgba(255,255,255,.7);}
.section-title{display:flex;justify-content:space-between;align-items:center;margin:28px 0 15px}
.section-title h3{font-size:15px}
.section-title span{color:var(--muted);font-size:11px}
.grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:15px}
.card{background:linear-gradient(145deg,var(--card-a),var(--card-b));border:1px solid var(--border);border-radius:18px;padding:19px;min-width:0;transition:transform .2s,border-color .2s;}
.card:hover{transform:translateY(-3px);border-color:#37dfff55}
.card-icon{height:43px;width:43px;display:grid;place-items:center;border-radius:13px;background:#18334b;color:var(--cyan);font-size:21px;margin-bottom:15px;}
body[data-theme="light"] .card-icon{background:#e0f2fe;}
.card h3{font-size:14px;margin-bottom:6px}
.card p{color:var(--muted);font-size:11px}
.card-value{font-size:24px;font-weight:700;margin-top:14px}
.accent-purple .card-icon{color:var(--purple);background:#302449}
body[data-theme="light"] .accent-purple .card-icon{background:#ede9fe;}
.accent-green .card-icon{color:var(--green);background:#17372e}
body[data-theme="light"] .accent-green .card-icon{background:#d1fae5;}
.accent-red .card-icon{color:var(--red);background:#3c2430}
body[data-theme="light"] .accent-red .card-icon{background:#fee2e2;}
.panel{display:none;animation:fade .3s ease}
.panel.active{display:block}
@keyframes fade{from{opacity:0;transform:translateY(7px)}to{opacity:1;transform:translateY(0)}}
.control-row{display:flex;flex-wrap:wrap;gap:10px;margin-top:18px}
.btn{border:1px solid var(--border);background:#1b2b43;color:var(--text);border-radius:11px;padding:11px 16px;font-size:12px;transition:.2s;}
body[data-theme="light"] .btn{background:#f1f5f9;}
.btn:hover{border-color:var(--cyan);color:var(--cyan)}
.btn.primary{background:linear-gradient(120deg,#087da0,#4b61bb);border:none;color:#fff}
body[data-theme="light"] .btn.primary{background:linear-gradient(120deg,#0891b2,#7c3aed);}
.btn.danger{background:#482438;color:#ff9aaa}
body[data-theme="light"] .btn.danger{background:#fee2e2;color:#dc2626;}
input{background:#091525;color:white;border:1px solid var(--border);border-radius:11px;padding:13px;width:100%;outline:none;margin-top:12px;}
body[data-theme="light"] input{background:#ffffff;color:#0f172a;}
input:focus{border-color:var(--cyan)}
.range{accent-color:var(--cyan);margin-top:20px}
.timer{text-align:center;padding:30px 10px}
.timer-circle{width:210px;height:210px;margin:20px auto;border:8px solid #243957;border-top-color:var(--cyan);border-right-color:var(--purple);border-radius:50%;display:grid;place-items:center;box-shadow:0 0 35px #37dfff18;}
body[data-theme="light"] .timer-circle{border-color:#cbd5e1;}
.timer-time{font-size:39px;font-weight:700;letter-spacing:2px}
.timer-label{font-size:11px;color:var(--muted);margin-top:7px}
.output{margin-top:15px;padding:16px;border-radius:12px;background:#071321;color:var(--green);font:12px/1.7 monospace;white-space:pre-wrap;overflow-wrap:anywhere;min-height:65px;}
body[data-theme="light"] .output{background:#f1f5f9;color:#059669;}
.network{padding:13px;background:#0e1c2e;border-radius:10px;margin-top:9px;font-size:12px;cursor:pointer;transition:.2s}
body[data-theme="light"] .network{background:#f1f5f9;}
.network:hover{background:#1a3048}
.mobile-nav{display:none}
.gamewrap{display:grid;grid-template-columns:minmax(0,1fr) 230px;gap:14px}
.gameinfo{background:#0b1728;border:1px solid var(--border);border-radius:15px;padding:15px}
body[data-theme="light"] .gameinfo{background:#f8fafc;}
.score{font-size:25px;font-weight:750;color:var(--cyan)}
.pad{display:grid;grid-template-columns:repeat(3,52px);gap:7px;justify-content:center;margin:15px auto}
.pad button{height:48px;border-radius:12px;background:#1a3450;border:1px solid var(--border);font-size:19px;touch-action:none;user-select:none;color:var(--text);cursor:pointer;}
body[data-theme="light"] .pad button{background:#e2e8f0;}
.pad .empty{visibility:hidden}
.shooterpad{display:flex;gap:10px;justify-content:center;margin:15px auto}
.shooterpad button{min-width:74px;height:53px;touch-action:none;user-select:none}
.pet-stage{min-height:190px;display:grid;place-items:center;position:relative;overflow:hidden;border:1px solid var(--border);border-radius:16px;background:radial-gradient(circle at 50% 65%,#163b59 0%,#101a2c 48%,transparent 78%);margin:8px 0 14px}
.pet-avatar{width:126px;height:126px;position:relative;animation:pet-float 2.2s ease-in-out infinite;filter:drop-shadow(0 0 20px #37dfff55)}
.pet-evolution-hint{font-size:11px;color:var(--muted);margin-top:7px;text-align:right}
.pet-stage.evo-teen .pet-body{border-radius:38% 38% 32% 32%;box-shadow:inset -9px -10px 0 #1b6d9b55,0 0 25px #37dfff88}
.pet-stage.evo-teen .pet-ear{height:42px;width:34px}
.pet-stage.evo-teen .pet-avatar:before{content:"";position:absolute;z-index:3;left:56px;top:17px;width:14px;height:17px;background:linear-gradient(135deg,#c8a6ff,#7c5cff);clip-path:polygon(50% 0,100% 100%,0 100%);filter:drop-shadow(0 0 5px #a78bfa)}
.pet-stage.evo-adult .pet-body{width:100px;height:88px;left:13px;top:28px;border-radius:36% 36% 30% 30%;border-width:4px;box-shadow:inset -10px -11px 0 #1b6d9b66,0 0 30px #9b8cff99}
.pet-stage.evo-adult .pet-ear{height:45px;width:36px;background:linear-gradient(145deg,#d7c7ff,#8065e8)}
.pet-stage.evo-adult .pet-avatar:before{content:"✦";position:absolute;z-index:4;left:51px;top:4px;color:#ffe79a;font-size:24px;text-shadow:0 0 10px #ffe79a}
.pet-stage.evo-adult{background:radial-gradient(circle at 50% 60%,#49336f 0%,#101a2c 55%,transparent 80%)}


.pet-stage.evolving{animation:pet-evolve-flash .32s ease-in-out 9;border-color:#ffe79a;box-shadow:0 0 28px #a78bfa66,inset 0 0 24px #37dfff22}
.pet-stage.evolving .pet-avatar{animation:pet-evolve-grow .8s cubic-bezier(.2,.8,.2,1) 3!important}
.pet-stage.mood-bored .pet-mouth{width:10px;height:3px;left:59px;top:85px;border:0;border-radius:4px;background:#10233d}
.pet-stage.mood-bored .pet-fx{opacity:.7;animation:pet-zzz 2.4s ease-in-out infinite}
.pet-stage:not(.action-sleep) .pet-eye{animation:pet-blink 5.2s infinite}
.pet-stage.action-sleep .pet-eye,.pet-stage.mood-sleepy .pet-eye{animation:none}
@keyframes pet-blink{0%,43%,47%,100%{transform:scaleY(1)}45%{transform:scaleY(.12)}}
@keyframes pet-evolve-flash{0%,100%{filter:brightness(1)}50%{filter:brightness(1.8)}}
@keyframes pet-evolve-grow{0%{transform:scale(.86) translateY(4px)}55%{transform:scale(1.13) translateY(-10px)}100%{transform:scale(1) translateY(0)}}
@media(prefers-reduced-motion:reduce){.pet-avatar,.pet-shadow,.pet-fx,.pet-stage.evolving{animation:none!important}.pet-stage.evolving .pet-avatar{animation:none!important}}

.pet-body{position:absolute;left:17px;top:31px;width:92px;height:82px;border-radius:42% 42% 38% 38%;background:linear-gradient(145deg,#b9f5ff,#37dfff 58%,#4e78d9);border:3px solid #d8fbff;box-shadow:inset -9px -10px 0 #1b6d9b55,0 0 22px #37dfff55}
.pet-ear{position:absolute;top:20px;width:31px;height:37px;background:#37dfff;border:3px solid #d8fbff;border-radius:70% 70% 20% 20%;z-index:0}.pet-ear.left{left:23px;transform:rotate(-22deg)}.pet-ear.right{right:23px;transform:rotate(22deg)}
.pet-eye{position:absolute;top:61px;width:9px;height:13px;border-radius:50%;background:#10233d;z-index:2}.pet-eye.left{left:43px}.pet-eye.right{right:43px}
.pet-mouth{position:absolute;left:58px;top:82px;width:12px;height:8px;border-bottom:3px solid #10233d;border-radius:0 0 12px 12px;z-index:2}
.pet-cheek{position:absolute;top:80px;width:13px;height:7px;border-radius:50%;background:#ff9bb3;opacity:.85;z-index:2}.pet-cheek.left{left:31px}.pet-cheek.right{right:31px}
.pet-shadow{position:absolute;bottom:18px;width:76px;height:12px;border-radius:50%;background:#0008;filter:blur(6px);animation:pet-shadow 2.2s ease-in-out infinite}
.pet-fx{position:absolute;top:23px;right:calc(50% - 83px);font-size:22px;opacity:0;transform:translateY(8px)}
.pet-stage.action-play .pet-avatar{animation:pet-hop .42s ease-in-out infinite}.pet-stage.action-feed .pet-avatar{animation:pet-nibble .18s ease-in-out infinite}.pet-stage.action-sleep .pet-avatar{animation:pet-sleep 2.8s ease-in-out infinite}.pet-stage.action-levelup .pet-avatar{animation:pet-celebrate .5s ease-in-out infinite}.pet-stage.action-pet .pet-avatar{animation:pet-loved .55s ease-in-out infinite}
.pet-stage.mood-sad .pet-mouth,.pet-stage.mood-hungry .pet-mouth{top:87px;border-bottom:0;border-top:3px solid #10233d;border-radius:12px 12px 0 0}
.pet-stage.action-sleep .pet-eye,.pet-stage.mood-sleepy .pet-eye{height:3px;top:67px;border-radius:4px}.pet-stage.action-sleep .pet-fx,.pet-stage.mood-sleepy .pet-fx{opacity:1;content:"Zz";animation:pet-zzz 1.5s ease-in-out infinite}
.pet-stage.action-levelup .pet-fx{opacity:1;animation:pet-zzz .7s ease-in-out infinite}.pet-stage.action-play .pet-fx{opacity:1}.pet-level-row{display:flex;justify-content:space-between;align-items:center;color:var(--muted);font-size:11px;margin-top:13px}.pet-xp{height:7px;background:#263850;border-radius:10px;overflow:hidden;margin-top:7px}.pet-xp span{display:block;height:100%;background:linear-gradient(90deg,var(--cyan),var(--purple));border-radius:10px;transition:width .35s}
@keyframes pet-float{0%,100%{transform:translateY(0) rotate(-2deg)}50%{transform:translateY(-7px) rotate(2deg)}}@keyframes pet-shadow{0%,100%{transform:scale(1);opacity:.55}50%{transform:scale(.78);opacity:.3}}@keyframes pet-hop{0%,100%{transform:translateY(0) rotate(-5deg)}50%{transform:translateY(-18px) rotate(5deg)}}@keyframes pet-nibble{0%,100%{transform:rotate(0) scale(1)}50%{transform:rotate(4deg) scale(.96)}}@keyframes pet-sleep{0%,100%{transform:translateY(3px) rotate(3deg)}50%{transform:translateY(7px) rotate(-3deg)}}@keyframes pet-celebrate{0%,100%{transform:translateY(0) rotate(-8deg)}50%{transform:translateY(-14px) rotate(8deg)}}@keyframes pet-loved{0%,100%{transform:scale(1)}50%{transform:scale(1.08)}}@keyframes pet-zzz{0%{transform:translateY(8px) scale(.7);opacity:0}50%{opacity:1}100%{transform:translateY(-12px) scale(1.1);opacity:0}}
.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:9px;margin:12px 0}
.stat{background:#0b1728;border:1px solid var(--border);border-radius:12px;padding:10px}
body[data-theme="light"] .stat{background:#f8fafc;}
.stat b{display:block;font-size:17px;margin-top:5px}
.bar{height:6px;background:#263850;border-radius:10px;overflow:hidden;margin-top:8px}
body[data-theme="light"] .bar{background:#e2e8f0;}
.bar span{display:block;height:100%;background:linear-gradient(90deg,var(--cyan),var(--purple));border-radius:10px}
.note{font-size:11px;color:var(--muted);line-height:1.6;margin-top:12px}
.pill{background:#10362d;border:1px solid #23684f;color:var(--green);border-radius:30px;padding:9px 14px;font-size:11px}
body[data-theme="light"] .pill{background:#dcfce7;border-color:#86efac;}
#pixelGrid{display:grid;grid-template-columns:repeat(32,1fr);gap:1px;background:#1a2a3d;padding:3px;border-radius:8px;max-width:min(100%,512px);margin:15px auto;}
body[data-theme="light"] #pixelGrid{background:#cbd5e1;}
.pixel-cell{aspect-ratio:1;cursor:pointer;transition:background .05s;background:#0a1525;user-select:none;touch-action:none}
body[data-theme="light"] .pixel-cell{background:#ffffff;}
.pixel-cell.on{background:#fff}
body[data-theme="light"] .pixel-cell.on{background:#0f172a;}
#qrPreview canvas{display:block;margin:15px auto;border-radius:8px;background:#fff;image-rendering:pixelated}
@media(max-width:1050px){.grid{grid-template-columns:repeat(2,minmax(0,1fr))}.gamewrap{grid-template-columns:1fr}}
@media(max-width:700px){
  .sidebar{display:none}
  .main{margin:0;width:100%;padding:20px 15px 100px}
  .topbar{margin-bottom:20px}
  .hero{padding:22px}
  .grid{grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
  .card{padding:14px}
  .card-icon{width:38px;height:38px}
  .card-value{font-size:20px}
  .mobile-nav{display:flex;position:fixed;bottom:0;left:0;right:0;justify-content:space-around;padding:12px 5px calc(12px + env(safe-area-inset-bottom));background:#0c1729ee;backdrop-filter:blur(20px);border-top:1px solid var(--border);z-index:10;}
  body[data-theme="light"] .mobile-nav{background:rgba(255,255,255,.95);}
  .mobile-nav button{background:none;border:none;color:var(--muted);font-size:10px;display:flex;flex-direction:column;align-items:center;gap:5px;cursor:pointer;}
  .mobile-nav button span{font-size:19px}
  .mobile-nav button.active{color:var(--cyan)}
  .timer-circle{width:185px;height:185px}
  .timer-time{font-size:34px}
  .gamewrap{grid-template-columns:1fr}
  .stats{gap:5px}
  .stat{padding:8px}
}
@media(max-width:370px){.grid{grid-template-columns:1fr}}

/* ===== CYBERPUNK UI/UX LAYER ===== */
:root{--bg:#060914;--panel:#0c1427;--panel2:#121e36;--cyan:#42f5f5;--purple:#b66bff;--green:#55f2b2;--border:rgba(66,245,245,.16);--bg-grad1:#102b49;--bg-grad2:#281044;--card-a:#101d34;--card-b:#0a1224;--side-bg:rgba(5,9,20,.92);--hero-a:#102b49;--hero-b:#21123b}
body{background-image:linear-gradient(rgba(66,245,245,.025) 1px,transparent 1px),linear-gradient(90deg,rgba(66,245,245,.025) 1px,transparent 1px),radial-gradient(ellipse at 10% 0%,var(--bg-grad1),transparent 42%),radial-gradient(ellipse at 100% 30%,var(--bg-grad2),transparent 38%);background-size:32px 32px,32px 32px,auto,auto}
.sidebar{border-right-color:rgba(66,245,245,.22);box-shadow:8px 0 40px #0003}
.brand-icon{border:1px solid #42f5f555;box-shadow:0 0 18px #42f5f533,inset 0 0 14px #42f5f522}
.nav-item{border:1px solid transparent}.nav-item:hover,.nav-item.active{background:linear-gradient(100deg,#42f5f51c,#b66bff12);border-color:#42f5f544;box-shadow:inset 3px 0 0 var(--cyan),0 0 18px #42f5f510}
.main{max-width:1600px}.topbar{padding-bottom:16px;border-bottom:1px solid var(--border)}.topbar h1{letter-spacing:.02em;text-shadow:0 0 22px #42f5f522}
.status,.pill{box-shadow:0 0 18px #55f2b21c}.hero{border-color:#42f5f544;box-shadow:0 14px 55px #0003,inset 0 0 40px #42f5f508}
.card{box-shadow:0 12px 35px #0002,inset 0 1px 0 #ffffff08}.card:hover{box-shadow:0 12px 36px #0004,0 0 22px #42f5f51a;border-color:#42f5f577}
.card-icon{border:1px solid #42f5f526;box-shadow:inset 0 0 15px #42f5f510}.btn{background:linear-gradient(145deg,#172742,#101a2d);border-color:#42f5f52b}.btn.primary{background:linear-gradient(110deg,#087e9a,#6240a6);box-shadow:0 0 20px #42f5f522}.output{border:1px solid #55f2b233;box-shadow:inset 0 0 22px #55f2b208}
.category-grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:14px}.category-tile{cursor:pointer;min-height:145px}.category-tile .card-value{color:var(--cyan)}.eyebrow{color:var(--cyan);font:10px monospace;letter-spacing:2px}.hub-intro{padding:22px;border:1px solid var(--border);border-radius:18px;background:linear-gradient(120deg,#102b4933,#28104455);margin-bottom:18px}
@media(max-width:700px){.category-grid{grid-template-columns:repeat(2,minmax(0,1fr))}.mobile-nav{background:rgba(5,9,20,.96);border-top-color:#42f5f544;box-shadow:0 -8px 30px #0005}.mobile-nav button.active{color:var(--cyan);text-shadow:0 0 14px #42f5f5}.mobile-nav button{min-width:52px}}
@media(max-width:370px){.category-grid{grid-template-columns:1fr}}
</style>
</head>)rawpart1";

