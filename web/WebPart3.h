#pragma once
const char HTML_P3[] PROGMEM = R"rawpart3(
<section class="panel active" id="home">
  <div class="hero">
    <small>WELCOME TO YOUR DEVICE</small>
    <h2>Keychain OS V3 Pro</h2>
    <p>Tools, pet, arcade, audio, and creative studio — all in one pocket companion.</p>
    <div class="ip">⌁ 192.168.4.1 · LOCAL NETWORK</div>
  </div>
  <div class="section-title"><h3>Quick Overview</h3><span>Live device data</span></div>
  <div class="grid">
    <div class="card"><div class="card-icon">▦</div><h3>CPU Frequency</h3><p>Processor speed</p><div class="card-value" id="cpuHome">-- MHz</div></div>
    <div class="card accent-purple"><div class="card-icon">◈</div><h3>Free Memory</h3><p>Available heap</p><div class="card-value" id="heapHome">-- KB</div></div>
    <div class="card accent-green"><div class="card-icon">⌁</div><h3>WiFi Clients</h3><p>Connected devices</p><div class="card-value" id="clientsHome">--</div></div>
    <div class="card accent-red"><div class="card-icon">◷</div><h3>Uptime</h3><p>Device running time</p><div class="card-value" id="uptimeHome">--</div></div>
    <div class="card"><h3>Snake Best</h3><p>This session</p><div class="card-value" id="snakeBestHome">0</div></div>
    <div class="card"><h3>Shooter Best</h3><p>This session</p><div class="card-value" id="shooterBestHome">0</div></div>
  </div>
  <div class="section-title"><h3>Quick Launch</h3><span>Tap to open</span></div>
  <div class="grid">
    <div class="card accent-purple" onclick="showPage('pet')"><div class="card-icon">♡</div><h3>Digital Pet</h3><p>Feed · Play · Sleep</p><div class="card-value">Meet →</div></div>
    <div class="card accent-green" onclick="showPage('snake')"><div class="card-icon">〰</div><h3>Snake Game</h3><p>Classic OLED arcade</p><div class="card-value">Play →</div></div>
    <div class="card accent-red" onclick="showPage('shooter')"><div class="card-icon">✦</div><h3>Space Shooter</h3><p>Defend the galaxy</p><div class="card-value">Launch →</div></div>
    <div class="card" onclick="showPage('audio')"><div class="card-icon">♫</div><h3>Audio Visualizer</h3><p>Live equalizer</p><div class="card-value">Open →</div></div>
    <div class="card" onclick="showPage('pixelart')"><div class="card-icon">✎</div><h3>Pixel Art Board</h3><p>Draw on the OLED</p><div class="card-value">Draw →</div></div>
    <div class="card" onclick="showPage('qr')"><div class="card-icon">⊞</div><h3>QR Generator</h3><p>Render QR on OLED</p><div class="card-value">Create →</div></div>
  </div>
</section>

<section class="panel" id="system">
  <div class="section-title"><h3>System Information</h3><span>ESP32 hardware</span></div>
  <div class="grid">
    <div class="card"><div class="card-icon">▦</div><h3>CPU Frequency</h3><div class="card-value" id="cpuSystem">--</div></div>
    <div class="card accent-purple"><div class="card-icon">◈</div><h3>Free Heap</h3><div class="card-value" id="heapSystem">--</div></div>
    <div class="card accent-green"><div class="card-icon">▤</div><h3>Flash Size</h3><div class="card-value" id="flashSystem">--</div></div>
    <div class="card"><div class="card-icon">⌁</div><h3>WiFi Clients</h3><div class="card-value" id="clientsSystem">--</div></div>
  </div>
</section>

<section class="panel" id="timer">
  <div class="card timer">
    <div class="section-title"><h3>Focus Timer</h3><span>Pomodoro technique</span></div>
    <div class="timer-circle"><div><div class="timer-time" id="timerDisplay">25:00</div><div class="timer-label" id="timerStatus">READY TO FOCUS</div></div></div>
    <div class="control-row" style="justify-content:center">
      <button class="btn primary" onclick="timerAction('start')">▶ Start</button>
      <button class="btn" onclick="timerAction('pause')">Ⅱ Pause</button>
      <button class="btn danger" onclick="timerAction('reset')">↻ Reset</button>
    </div>
    <div class="control-row" style="justify-content:center">
      <button class="btn" onclick="setMode('focus')">25 Min Focus</button>
      <button class="btn" onclick="setMode('short')">5 Min Break</button>
      <button class="btn" onclick="setMode('long')">15 Min Break</button>
    </div>
  </div>
</section>

<section class="panel" id="notification">
  <div class="card">
    <h3>Wireless Notification Center</h3>
    <p style="margin-top:8px;color:var(--muted)">Send a message to your ESP32 OLED.</p>
    <input id="notificationInput" maxlength="80" placeholder="Write your notification...">
    <div class="control-row">
      <button class="btn primary" onclick="sendNotification()">Send Notification</button>
      <button class="btn" onclick="clearNotification()">Clear</button>
    </div>
    <div class="output" id="notificationResult">Waiting for notification...</div>
  </div>
</section>

<section class="panel" id="pet">
  <div class="card">
    <div class="section-title"><h3>Your Digital Pet</h3><div style="display:flex;gap:7px;align-items:center"><span class="pill" id="petEvolution">BABY</span><span class="pill" id="mood">Happy</span></div></div>
    <div class="pet-stage mood-happy action-idle" id="petStage" aria-label="Animated digital pet">
      <div class="pet-shadow"></div><div class="pet-fx" id="petFx">✦</div>
      <div class="pet-avatar" id="petAvatar"><div class="pet-ear left"></div><div class="pet-ear right"></div><div class="pet-body"></div><div class="pet-eye left"></div><div class="pet-eye right"></div><div class="pet-cheek left"></div><div class="pet-cheek right"></div><div class="pet-mouth"></div></div>
    </div>
    <div style="text-align:center;color:var(--muted);font-size:12px" id="petAction">Your buddy is waiting for you.</div>
    <div class="pet-level-row"><span id="petLevel">LEVEL 1 · BABY</span><span id="petXpText">0 / 100 XP</span></div><div class="pet-xp"><span id="petXpBar" style="width:0%"></span></div><div class="pet-evolution-hint" id="petEvolutionHint">Next evolution: TEEN at Level 5</div>
    <div class="stats">
      <div class="stat"><span style="font-size:11px;color:var(--muted)">Happiness</span><b id="happy">75%</b><div class="bar"><span id="happyBar" style="width:75%"></span></div></div>
      <div class="stat"><span style="font-size:11px;color:var(--muted)">Energy</span><b id="energy">80%</b><div class="bar"><span id="energyBar" style="width:80%"></span></div></div>
      <div class="stat"><span style="font-size:11px;color:var(--muted)">Fullness</span><b id="full">75%</b><div class="bar"><span id="fullBar" style="width:75%"></span></div></div>
    </div>
    <div class="control-row">
      <button class="btn primary" onclick="pet('feed')">🍎 Feed</button>
      <button class="btn" onclick="pet('play')">🎾 Play</button>
      <button class="btn" onclick="pet('sleep')">💤 Sleep</button>
      <button class="btn" onclick="pet('pet')">♡ Pet</button>
    </div>
    <p class="note">Your pet grows with every interaction. Progress is saved on the device.</p>
  </div>
</section>

<section class="panel" id="snake">
  <div class="gamewrap">
    <div class="card">
      <div class="section-title"><h3>Snake Arcade</h3><span class="pill">OLED GAME</span></div>
      <p style="color:var(--muted);font-size:12px">Use the directional pad to guide the snake and eat the food. Games auto-pause when you leave this panel.</p>
      <div class="control-row">
        <button class="btn primary" onclick="game('snake','start')">▶ Start / Resume</button>
        <button class="btn" onclick="game('snake','reset')">↻ New Game</button>
        <button class="btn" onclick="game('snake','pause')">Ⅱ Pause</button>
      </div>
      <div class="pad">
        <button class="empty">·</button><button onclick="game('snake','up')">▲</button><button class="empty">·</button>
        <button onclick="game('snake','left')">◀</button><button onclick="game('snake','down')">▼</button><button onclick="game('snake','right')">▶</button>
      </div>
    </div>
    <div class="gameinfo">
      <div style="color:var(--muted);font-size:11px">CURRENT SCORE</div>
      <div class="score" id="snakeScore">0</div>
      <div style="color:var(--muted);font-size:11px;margin-top:18px">BEST (saved)</div>
      <div class="score" id="snakeBest">0</div>
      <div class="note" id="snakeState">Ready to play.</div>
    </div>
  </div>
</section>

<section class="panel" id="shooter">
  <div class="gamewrap">
    <div class="card">
      <div class="section-title"><h3>Space Shooter</h3><span class="pill">OLED GAME</span></div>
      <p style="color:var(--muted);font-size:12px">Move your ship and fire at incoming enemies. Games auto-pause when you leave this panel.</p>
      <div class="control-row">
        <button class="btn primary" onclick="game('shooter','start')">▶ Start</button>
        <button class="btn" onclick="game('shooter','reset')">↻ Restart</button>
        <button class="btn" onclick="game('shooter','pause')">Ⅱ Pause</button>
      </div>
      <div class="shooterpad">
        <button class="btn" id="leftBtn">◀ MOVE</button>
        <button class="btn primary" id="fireBtn">✦ FIRE</button>
        <button class="btn" id="rightBtn">MOVE ▶</button>
      </div>
    </div>
    <div class="gameinfo">
      <div style="color:var(--muted);font-size:11px">CURRENT SCORE</div>
      <div class="score" id="shooterScore">0</div>
      <div style="color:var(--muted);font-size:11px;margin-top:18px">BEST (saved)</div>
      <div class="score" id="shooterBest">0</div>
      <div class="note" id="shooterState">Ready for launch.</div>
    </div>
  </div>
</section>

<section class="panel" id="audio">
  <div class="card">
    <div class="section-title"><h3>Audio Visualizer</h3><span class="pill">LIVE EQUALIZER</span></div>
    <p style="color:var(--muted);font-size:12px">Drive the OLED equalizer with a live audio level.</p>
    <label style="display:block;margin-top:20px;font-size:12px;font-weight:600">Audio Level</label>
    <input class="range" type="range" min="0" max="100" value="0" id="audioSlider" oninput="updateAudioUI(this.value)" onchange="sendAudio(this.value)">
    <p style="color:var(--cyan);font-size:24px;font-weight:700;margin-top:6px" id="audioLevelDisplay">0%</p>
    <div class="control-row">
      <button class="btn primary" onclick="startMic()">🎤 Use Microphone</button>
      <button class="btn" onclick="stopMic()">⏹ Stop Mic</button>
      <button class="btn danger" onclick="sendAudio(0);document.getElementById('audioSlider').value=0;updateAudioUI(0)">Mute</button>
    </div>
    <p class="note" id="micStatus">Drag the slider for manual control, or use the microphone for real-time audio levels.</p>
    <p class="note">The OLED shows a 16-bar animated equalizer with peak-hold markers. Mic stops automatically when you leave this panel.</p>
  </div>
</section>

<section class="panel" id="pixelart">
  <div class="card">
    <div class="section-title"><h3>Pixel Drawing Board</h3><span class="pill">32×16 GRID</span></div>
    <p style="color:var(--muted);font-size:12px">Tap cells to toggle them. Send to OLED to render.</p>
    <div id="pixelGrid"></div>
    <div class="control-row" style="justify-content:center">
      <button class="btn primary" onclick="sendPixelArt()">📤 Send to OLED</button>
      <button class="btn" onclick="loadPixelArt()">↻ Load from OLED</button>
      <button class="btn danger" onclick="clearPixelArt()">Clear</button>
    </div>
    <p class="note">Each cell becomes a 4×4 pixel block on the 128×64 OLED — 32×16 = 128×64 exact fit.</p>
  </div>
</section>

<section class="panel" id="qr">
  <div class="card">
    <div class="section-title"><h3>QR Code Generator</h3><span class="pill">OLED DISPLAY</span></div>
    <p style="color:var(--muted);font-size:12px">Type text or URL — QR appears on OLED and previews here.</p>
    <input id="qrInput" maxlength="106" placeholder="https://example.com or any text">
    <div class="control-row">
      <button class="btn primary" onclick="generateQR()">⊞ Generate QR</button>
      <button class="btn" onclick="qrInput.value='';qrResult.innerText='Ready.';document.getElementById('qrPreview').innerHTML=''">Clear</button>
    </div>
    <div class="output" id="qrResult">Ready to generate.</div>
    <div id="qrPreview"></div>
    <p class="note">Up to 53 chars fit at 2× scale (best scannability). Longer text uses 1× scale. Max 106 chars (v5 byte mode).</p>
  </div>
</section>

<section class="panel" id="wifi">
  <div class="card">
    <div class="section-title"><h3>WiFi Network Scanner</h3><span class="pill">SIGNAL ANALYSIS</span></div>
    <p style="color:var(--muted);font-size:12px">Tap any network to view its signal on the OLED display.</p>
    <div class="control-row"><button class="btn primary" onclick="scanWifi()">⌁ Start Scan</button></div>
    <div class="output" id="wifiResults">Ready to scan.</div>
    <div id="wifiList"></div>
  </div>
</section>

<section class="panel" id="terminal">
  <div class="card">
    <h3>Mini System Terminal</h3>
    <p style="color:var(--muted);margin-top:8px;font-size:12px">Execute supported device commands.</p>
    <input id="terminalInput" maxlength="30" placeholder="Type help, status, uptime, heap">
    <div class="control-row"><button class="btn primary" onclick="runCommand()">Execute</button></div>
    <div class="output" id="terminalOutput">KEYCHAIN OS TERMINAL READY</div>
  </div>
</section>

<section class="panel" id="settings">
  <div class="card">
    <h3>Display Settings</h3>
    <p style="color:var(--muted);margin-top:8px;font-size:12px">Control OLED contrast and screen power. Contrast changes the SSD1306 panel drive level; it is not a backlight brightness control.</p>
    <label style="display:block;margin-top:20px;font-size:12px">OLED Contrast</label>
    <input class="range" type="range" min="0" max="100" value="100" id="brightness" oninput="brightnessValue.innerText=this.value+'%'" onchange="setBrightness(this.value)">
    <p id="brightnessValue" style="color:var(--cyan)">100%</p>
    <div class="control-row">
      <button class="btn primary" onclick="screenControl('on')">Screen ON</button>
      <button class="btn danger" onclick="screenControl('off')">Screen OFF</button>
    </div>
  </div>
  <div class="card" style="margin-top:15px">
    <h3>Dashboard Theme</h3>
    <p style="color:var(--muted);margin-top:8px;font-size:12px">Change the web dashboard look. Saved to device.</p>
    <div class="control-row">
      <button class="btn" onclick="setTheme('dark')">🌙 Dark</button>
      <button class="btn" onclick="setTheme('light')">☀ Light</button>
    </div>
    <p class="note" id="themeStatus">Current theme: dark</p>
  </div>
  <div class="card" style="margin-top:15px">
    <h3>Screen Transitions</h3>
    <p style="color:var(--muted);margin-top:8px;font-size:12px">Toggle the wipe animation between OLED screens. Saved to device.</p>
    <div class="control-row">
      <button class="btn" onclick="setTransition('on')">Transitions ON</button>
      <button class="btn" onclick="setTransition('off')">OFF</button>
    </div>
    <p class="note" id="transitionStatus">Current: ON</p>
  </div>
  <div class="card" style="margin-top:15px">
    <h3>Phone Clock Synchronization</h3>
    <p style="color:var(--muted);margin-top:8px;font-size:12px">Synchronize the device clock display with your phone.</p>
    <button class="btn primary" style="margin-top:15px" onclick="syncClock()">Sync Phone Time</button>
  </div>
</section>

<section class="panel" id="arcade"><div class="hub-intro"><div class="eyebrow">02 / ARCADE</div><h2 style="margin:9px 0">Pocket Arcade</h2><p style="color:var(--muted);font-size:13px">Your OLED-powered companions and games.</p></div><div class="category-grid"><div class="card category-tile" onclick="showPage('pet')"><div class="card-icon">♡</div><h3>Digital Pet</h3><p>Feed · Play · Sleep</p><div class="card-value">OPEN ↗</div></div><div class="card category-tile" onclick="showPage('snake')"><div class="card-icon">〰</div><h3>Snake Game</h3><p>Classic arcade</p><div class="card-value">PLAY ↗</div></div><div class="card category-tile" onclick="showPage('shooter')"><div class="card-icon">✦</div><h3>Space Shooter</h3><p>Defend the galaxy</p><div class="card-value">LAUNCH ↗</div></div></div></section>
<section class="panel" id="studio"><div class="hub-intro"><div class="eyebrow">03 / STUDIO</div><h2 style="margin:9px 0">Creative Studio</h2><p style="color:var(--muted);font-size:13px">Create, encode and visualize directly on your keychain.</p></div><div class="category-grid"><div class="card category-tile" onclick="showPage('pixelart')"><div class="card-icon">✎</div><h3>Pixel Drawing</h3><p>32×16 OLED canvas</p><div class="card-value">DRAW ↗</div></div><div class="card category-tile" onclick="showPage('qr')"><div class="card-icon">⊞</div><h3>QR Generator</h3><p>Text and URL to QR</p><div class="card-value">CREATE ↗</div></div><div class="card category-tile" onclick="showPage('audio')"><div class="card-icon">♫</div><h3>Music Visualizer</h3><p>Phone mic or manual</p><div class="card-value">VISUALIZE ↗</div></div></div></section>
<section class="panel" id="tools"><div class="hub-intro"><div class="eyebrow">04 / TOOLS</div><h2 style="margin:9px 0">System Tools</h2><p style="color:var(--muted);font-size:13px">Network diagnostics and command-line controls.</p></div><div class="category-grid"><div class="card category-tile" onclick="showPage('wifi')"><div class="card-icon">⌁</div><h3>WiFi Scanner</h3><p>Nearby network analysis</p><div class="card-value">SCAN ↗</div></div><div class="card category-tile" onclick="showPage('terminal')"><div class="card-icon">⌘</div><h3>Mini Terminal</h3><p>Device commands</p><div class="card-value">EXECUTE ↗</div></div><div class="card category-tile" onclick="showPage('system')"><div class="card-icon">▦</div><h3>System Monitor</h3><p>Heap, CPU, uptime</p><div class="card-value">MONITOR ↗</div></div></div></section>
</main>
</div>)rawpart3";

