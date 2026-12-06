/**
 * Pack & Check — Freenove ESP32-S3 N16R8 + OV3660
 *
 * Flow:
 *   IDLE → quẹt thẻ NV → READY
 *   READY → Serial "PACK" (hoặc QR waybill) → RECORDING (ghi MJPEG lên microSD)
 *   RECORDING → hết 8s / "STOP" → FINISH (file /pack/ORD-….mjpeg)
 *   FINISH → "RESET" hoặc quẹt thẻ → READY
 *
 * Board: ESP32S3 Dev Module · PSRAM OPI · Huge APP
 * Libs: MFRC522, Adafruit SSD1306, Adafruit GFX
 */

#include "config.h"
#include "serial_log.h"
#include "camera_mod.h"
#include "sd_mod.h"
#include "rfid_mod.h"
#include "oled_mod.h"
#include "pack_fsm.h"

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(200);
  slog("======== Pack & Check ========");
  slog("Freenove ESP32-S3 N16R8 + OV3660");

  bool okCam = cameraBegin();
  bool okSd = sdBegin();
  bool okRfid = rfidBegin();
  bool okOled = oledBegin();

  if (!okCam) slog("[boot] CAMERA required — halt");
  if (!okSd) slog("[boot] SD missing — không ghi được video");
  if (!okRfid) slog("[boot] RFID optional warn");
  if (!okOled) slog("[boot] OLED optional warn");

  if (!okCam) {
    while (true) delay(1000);
  }

  packBegin();
  slog("Serial cmds: PACK | STOP | RESET");
  slog("Wiring: CAM/SD onboard · RFID SS1 SCK21 MOSI14 MISO3 RST46 · OLED 41/42 · BUZZ 45");
}

void loop() {
  packTick();
  delay(5);
}
