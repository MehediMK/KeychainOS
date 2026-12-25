#pragma once
// ==========================================
// QR
// ==========================================
#if QR_LIB_AVAILABLE
void generateQR(const String& text) {
  String t = text;
  if (t.length() > 106) t = t.substring(0, 106);
  int len = t.length();
  int version = 1;
  if      (len > 78) version = 5;
  else if (len > 53) version = 4;
  else if (len > 32) version = 3;
  else if (len > 17) version = 2;

  static uint8_t qrBuf[256];
  QRCode qr;
  qrcode_initBytes(&qr, qrBuf, version, 0, (uint8_t*)t.c_str(), len);
  qrSize = qr.size;
  for (int y = 0; y < qrSize && y < 41; y++)
    for (int x = 0; x < qrSize && x < 41; x++)
      qrGrid[y][x] = qrcode_getModule(&qr, x, y);
  qrScale = 64 / qrSize;
  if (qrScale < 1) qrScale = 1;
  if (qrScale > 2) qrScale = 2;
  qrText = t;
}
#else
void generateQR(const String& text) { qrSize = 0; qrText = ""; }
#endif

