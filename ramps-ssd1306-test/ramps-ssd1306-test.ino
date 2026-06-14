#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define BTN_EN1     37
#define BTN_EN2     35
#define BTN_ENC     33
#define BEEPER_PIN  31

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

bool last_enc1 = HIGH;
bool last_enc2 = HIGH;
bool last_encs = HIGH;

void drawStateCircle(int x, int y, bool state) {
  if (state)
    display.drawCircle(x, y, 6, SSD1306_WHITE);  // HIGH = empty
  else
    display.fillCircle(x, y, 6, SSD1306_WHITE);  // LOW = filled
}

void updateIndicators(bool enc1, bool enc2, bool encs) {
  bool changed = false;

  if (enc1 != last_enc1) {
    display.fillRect(16, 34, 16, 16, SSD1306_BLACK);
    drawStateCircle(24, 40, enc1);
    last_enc1 = enc1;
    changed = true;
  }

  if (enc2 != last_enc2) {
    display.fillRect(56, 34, 16, 16, SSD1306_BLACK);
    drawStateCircle(64, 40, enc2);
    last_enc2 = enc2;
    changed = true;
  }

  if (encs != last_encs) {
    display.fillRect(96, 34, 16, 16, SSD1306_BLACK);
    drawStateCircle(104, 40, encs);
    last_encs = encs;
    changed = true;
  }

  if (changed)
    display.display();
}

void setup() {
  pinMode(BTN_EN1, INPUT_PULLUP);
  pinMode(BTN_EN2, INPUT_PULLUP);
  pinMode(BTN_ENC, INPUT_PULLUP);

  pinMode(BEEPER_PIN, OUTPUT);
  digitalWrite(BEEPER_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    while (1);

  display.clearDisplay();

  // Title
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(24, 4);
  display.print(F("TESTING"));

  // Labels
  display.setCursor(18, 50);
  display.print(F("A"));

  display.setCursor(60, 50);
  display.print(F("B"));

  display.setCursor(100, 50);
  display.print(F("SW"));

  // Initial state
  last_enc1 = !digitalRead(BTN_EN1);
  last_enc2 = !digitalRead(BTN_EN2);
  last_encs = !digitalRead(BTN_ENC);

  last_enc1 = HIGH;
  last_enc2 = HIGH;
  last_encs = HIGH;

  updateIndicators(
    digitalRead(BTN_EN1),
    digitalRead(BTN_EN2),
    digitalRead(BTN_ENC)
  );

  drawStateCircle(24, 40, last_enc1);
  drawStateCircle(64, 40, last_enc2);
  drawStateCircle(104, 40, last_encs);

  display.display();
}

void loop() {
  const bool enc1 = digitalRead(BTN_EN1);
  const bool enc2 = digitalRead(BTN_EN2);
  const bool encs = digitalRead(BTN_ENC);

  // Sound buzzer while button held
  digitalWrite(BEEPER_PIN, !encs);

  // For a passive piezo, use this instead:
  // if (!encs) tone(BEEPER_PIN, 2000);
  // else noTone(BEEPER_PIN);

  updateIndicators(enc1, enc2, encs);

  delay(5);
}