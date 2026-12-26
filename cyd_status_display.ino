#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

#define XPT2046_IRQ  36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK  25
#define XPT2046_CS   33
#define TFT_BL       21

#define SCREEN_W 240
#define SCREEN_H 320

#define TS_MIN_X 200
#define TS_MAX_X 3700
#define TS_MIN_Y 240
#define TS_MAX_Y 3800

#define COLOR_WHITE     0xFFFF
#define COLOR_DARK_BG   0x10A2
#define COLOR_BUSY_BLUE 0x0359
#define COLOR_AVAIL_GRN 0x0C86
#define COLOR_MEET_RED  0xC8C2

TFT_eSPI tft = TFT_eSPI();
SPIClass touchSPI = SPIClass(VSPI);
XPT2046_Touchscreen ts(XPT2046_CS, XPT2046_IRQ);

enum StatusMode { STATUS_AVAILABLE, STATUS_BUSY, STATUS_MEETING };
StatusMode currentStatus = STATUS_AVAILABLE;
bool inMenu = false;

unsigned long lastTouchTime = 0;
unsigned long screenLockUntil = 0;

// Menu pills (full pill is the hit target)
const int BTN_X = 14, BTN_W = 212, BTN_H = 78;
const int BTN_Y_AVAIL = 48;
const int BTN_Y_BUSY  = 138;
const int BTN_Y_MEET  = 228;

void drawStatusScreen() {
  uint16_t bg = COLOR_AVAIL_GRN;
  const char* l1 = "Available";
  const char* l2 = nullptr;

  if (currentStatus == STATUS_BUSY) {
    bg = COLOR_BUSY_BLUE;
    l1 = "Busy";
  } else if (currentStatus == STATUS_MEETING) {
    bg = COLOR_MEET_RED;
    l1 = "In a";
    l2 = "Meeting";
  }

  tft.fillScreen(bg);
  tft.setTextColor(COLOR_WHITE, bg);
  tft.setTextDatum(MC_DATUM);
  tft.setFreeFont(&FreeSansBold24pt7b);

  if (!l2) {
    tft.drawString(l1, SCREEN_W / 2, SCREEN_H / 2);
  } else {
    tft.drawString(l1, SCREEN_W / 2, SCREEN_H / 2 - 28);
    tft.drawString(l2, SCREEN_W / 2, SCREEN_H / 2 + 26);
  }
}

void drawMenuButton(int y, uint16_t color, const char* label, const char* line2, bool active) {
  tft.fillRoundRect(BTN_X, y, BTN_W, BTN_H, 14, color);
  if (active) {
    tft.drawRoundRect(BTN_X, y, BTN_W, BTN_H, 14, COLOR_WHITE);
    tft.drawRoundRect(BTN_X + 1, y + 1, BTN_W - 2, BTN_H - 2, 13, COLOR_WHITE);
  }

  tft.setTextColor(COLOR_WHITE, color);
  tft.setTextDatum(MC_DATUM);

  if (!line2) {
    tft.setFreeFont(&FreeSansBold18pt7b);
    tft.drawString(label, BTN_X + BTN_W / 2, y + BTN_H / 2);
  } else {
    tft.setFreeFont(&FreeSansBold12pt7b);
    tft.drawString(label, BTN_X + BTN_W / 2, y + BTN_H / 2 - 13);
    tft.drawString(line2, BTN_X + BTN_W / 2, y + BTN_H / 2 + 13);
  }
}

void drawMenuScreen() {
  tft.fillScreen(COLOR_DARK_BG);
  tft.setTextColor(COLOR_WHITE, COLOR_DARK_BG);
  tft.setTextDatum(MC_DATUM);
  tft.setFreeFont(&FreeSansBold12pt7b);
  tft.drawString("Select Status", SCREEN_W / 2, 24);

  drawMenuButton(BTN_Y_AVAIL, COLOR_AVAIL_GRN, "Available", nullptr, currentStatus == STATUS_AVAILABLE);
  drawMenuButton(BTN_Y_BUSY,  COLOR_BUSY_BLUE, "Busy",      nullptr, currentStatus == STATUS_BUSY);
  drawMenuButton(BTN_Y_MEET,  COLOR_MEET_RED,  "In a",      "Meeting", currentStatus == STATUS_MEETING);
}

bool hitPill(int x, int y, int btnY) {
  return (x >= BTN_X && x <= BTN_X + BTN_W && y >= btnY && y <= btnY + BTN_H);
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  tft.init();
  tft.setRotation(0);

  touchSPI.begin(XPT2046_CLK, XPT2046_MISO, XPT2046_MOSI, XPT2046_CS);
  ts.begin(touchSPI);
  ts.setRotation(0);

  drawStatusScreen();
}

void loop() {
  if (ts.tirqTouched() && ts.touched()) {
    unsigned long now = millis();
    if (now - lastTouchTime < 220) return;
    lastTouchTime = now;

    TS_Point p = ts.getPoint();
    int x = constrain(map(p.x, TS_MIN_X, TS_MAX_X, 0, SCREEN_W), 0, SCREEN_W - 1);
    int y = constrain(map(p.y, TS_MIN_Y, TS_MAX_Y, 0, SCREEN_H), 0, SCREEN_H - 1);

    if (!inMenu) {
      if (now < screenLockUntil) return;
      inMenu = true;
      screenLockUntil = now + 250;
      drawMenuScreen();
      return;
    }

    if (now < screenLockUntil) return;

    if (hitPill(x, y, BTN_Y_AVAIL)) {
      currentStatus = STATUS_AVAILABLE;
      inMenu = false;
      screenLockUntil = now + 450;
      drawStatusScreen();
    } else if (hitPill(x, y, BTN_Y_BUSY)) {
      currentStatus = STATUS_BUSY;
      inMenu = false;
      screenLockUntil = now + 450;
      drawStatusScreen();
    } else if (hitPill(x, y, BTN_Y_MEET)) {
      currentStatus = STATUS_MEETING;
      inMenu = false;
      screenLockUntil = now + 450;
      drawStatusScreen();
    }
  }
}