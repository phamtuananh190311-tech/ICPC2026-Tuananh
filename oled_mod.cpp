#include "oled_mod.h"
#include "config.h"
#include "serial_log.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 g_oled(128, 64, &Wire, -1);

bool oledBegin() {
  Wire.begin(OLED_SDA, OLED_SCL);
  if (!g_oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    slog("[OLED] init FAIL");
    return false;
  }
  g_oled.clearDisplay();
  g_oled.setTextColor(SSD1306_WHITE);
  g_oled.setTextSize(1);
  oledShow("Pack & Check", "TAP STAFF CARD");
  slog("[OLED] OK");
  return true;
}

void oledShow(const char* line1, const char* line2) {
  g_oled.clearDisplay();
  g_oled.setCursor(0, 8);
  g_oled.println(line1);
  g_oled.setCursor(0, 28);
  g_oled.println(line2);
  g_oled.display();
}
