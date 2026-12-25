#pragma once
// ==========================================
// ROUTES
// ==========================================
void setupRoutes() {
  server.on("/",              HTTP_GET, handleRoot);
  server.on("/api/state",     HTTP_GET, handleState);
  server.on("/api/timer",     HTTP_GET, handleTimer);
  server.on("/api/notify",    HTTP_GET, handleNotification);
  server.on("/api/clock",     HTTP_GET, handleClock);
  server.on("/api/display",   HTTP_GET, handleDisplay);
  server.on("/api/scan",      HTTP_GET, handleScan);
  server.on("/api/showwifi",  HTTP_GET, handleShowWifi);
  server.on("/api/pixelart",  HTTP_GET, handlePixelArt);
  server.on("/api/qr",        HTTP_GET, handleQR);
  server.on("/api/terminal",  HTTP_GET, handleTerminal);
  server.on("/api/pet",       HTTP_GET, handlePet);
  server.on("/api/game",      HTTP_GET, handleGame);
  server.on("/api/mode",      HTTP_GET, handleMode);
  server.on("/api/audio",     HTTP_GET, handleAudio);
  server.on("/api/theme",     HTTP_GET, handleTheme);
  server.on("/api/transition",HTTP_GET, handleTransition);
  server.onNotFound([]() { server.send(404, "text/plain", "404 - Not Found"); });
}

