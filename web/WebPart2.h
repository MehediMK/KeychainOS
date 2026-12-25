#pragma once
const char HTML_P2[] PROGMEM = R"rawpart2(<body>
<div class="app">
<aside class="sidebar">
  <div class="brand"><div class="brand-icon">◈</div><div><h2>KEYCHAIN OS</h2><small>V3 PRO SYSTEM</small></div></div>
  <div class="nav-label">MAIN MENU</div>
  <div class="nav-item active" onclick="showPage('home',this)"><span class="nav-icon">⌂</span> Dashboard</div>
  <div class="nav-item" onclick="showPage('system',this)"><span class="nav-icon">▦</span> System Monitor</div>
  <div class="nav-item" onclick="showPage('timer',this)"><span class="nav-icon">◷</span> Pomodoro Timer</div>
  <div class="nav-item" onclick="showPage('notification',this)"><span class="nav-icon">♧</span> Notifications</div>
  <div class="nav-label">ARCADE</div>
  <div class="nav-item" onclick="showPage('pet',this)"><span class="nav-icon">♡</span> Digital Pet</div>
  <div class="nav-item" onclick="showPage('snake',this)"><span class="nav-icon">〰</span> Snake Game</div>
  <div class="nav-item" onclick="showPage('shooter',this)"><span class="nav-icon">✦</span> Space Shooter</div>
  <div class="nav-label">STUDIO</div>
  <div class="nav-item" onclick="showPage('audio',this)"><span class="nav-icon">♫</span> Audio Visualizer</div>
  <div class="nav-item" onclick="showPage('pixelart',this)"><span class="nav-icon">✎</span> Pixel Art Board</div>
  <div class="nav-item" onclick="showPage('qr',this)"><span class="nav-icon">⊞</span> QR Generator</div>
  <div class="nav-label">TOOLS</div>
  <div class="nav-item" onclick="showPage('wifi',this)"><span class="nav-icon">⌁</span> WiFi Scanner</div>
  <div class="nav-item" onclick="showPage('terminal',this)"><span class="nav-icon">⌘</span> Terminal</div>
  <div class="nav-item" onclick="showPage('settings',this)"><span class="nav-icon">⚙</span> Settings</div>
  <div class="connection"><span class="dot"></span> Device Connected<p style="color:var(--muted);margin-top:8px">192.168.4.1</p></div>
</aside>
<main class="main">
<header class="topbar">
  <div><h1 id="pageTitle">Dashboard</h1><p>Your personal smart companion</p></div>
  <div class="status"><span class="dot"></span> ONLINE</div>
</header>)rawpart2";

