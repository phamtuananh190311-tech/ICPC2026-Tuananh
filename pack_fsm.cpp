#include "pack_fsm.h"
#include "config.h"
#include "serial_log.h"
#include "camera_mod.h"
#include "sd_mod.h"
#include "rfid_mod.h"
#include "oled_mod.h"

static PackState g_state = PackState::Idle;
static char g_orderId[24] = "ORD-DEMO";
static char g_path[64];
static uint32_t g_recStarted = 0;
static const uint32_t REC_MS = 8000; // demo: ghi 8s rồi đóng file

static void beep(int n, int ms = 60) {
  for (int i = 0; i < n; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(ms);
    digitalWrite(BUZZER_PIN, LOW);
    delay(40);
  }
}

static void setLedRec(bool on) { digitalWrite(LED_REC_PIN, on ? HIGH : LOW); }

void packBegin() {
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_REC_PIN, OUTPUT);
  setLedRec(false);
  g_state = PackState::Idle;
  oledShow("Pack & Check", "TAP STAFF CARD");
  slog("[FSM] IDLE — quẹt thẻ NV");
}

PackState packState() { return g_state; }

const char* packStateName() {
  switch (g_state) {
    case PackState::Idle: return "IDLE";
    case PackState::Ready: return "READY";
    case PackState::Recording: return "RECORDING";
    case PackState::Finish: return "FINISH";
  }
  return "?";
}

static void startRecording() {
  // Demo: orderId cố định — thay bằng kết quả decode QR waybill
  strncpy(g_orderId, "ORD-2026-0042", sizeof(g_orderId) - 1);
  if (!sdStartVideo(g_orderId, g_path, sizeof(g_path))) {
    oledShow("SD ERROR", "CHECK CARD");
    beep(3, 80);
    return;
  }
  g_state = PackState::Recording;
  g_recStarted = millis();
  setLedRec(true);
  oledShow("REC", g_orderId);
  slogf("[FSM] RECORDING %s", g_orderId);
  beep(1);
}

static void stopRecording() {
  size_t n = sdStopVideo();
  setLedRec(false);
  g_state = PackState::Finish;
  oledShow("DONE", "HASH OK");
  slogf("[FSM] FINISH wrote %u bytes", (unsigned)n);
  sdListPack();
  beep(2, 50);
}

void packTick() {
  char uid[16];

  switch (g_state) {
    case PackState::Idle:
      if (rfidReadUid(uid, sizeof(uid))) {
        slogf("[RFID] %s", uid);
        if (rfidIsStaff(uid)) {
          g_state = PackState::Ready;
          oledShow("READY", "SCAN WAYBILL");
          slog("[FSM] READY — đặt đơn vào khung / bấm nút đóng gói");
          beep(1);
        } else {
          oledShow("INVALID CARD", uid);
          slog("[RFID] REJECT");
          beep(3, 80);
          delay(800);
          oledShow("Pack & Check", "TAP STAFF CARD");
        }
      }
      break;

    case PackState::Ready:
      // Serial lệnh: PACK = bắt đầu đóng gói (giả lập QR waybill OK)
      if (Serial.available()) {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        if (cmd.equalsIgnoreCase("PACK") || cmd.equalsIgnoreCase("REC")) {
          slog("[QR] waybill OK (serial PACK)");
          startRecording();
        }
      }
      // Hoặc quẹt lại thẻ để reset
      if (rfidReadUid(uid, sizeof(uid)) && rfidIsStaff(uid)) {
        slog("[RFID] already READY");
      }
      break;

    case PackState::Recording: {
      camera_fb_t* fb = cameraCapture();
      if (fb) {
        sdWriteFrame(fb->buf, fb->len);
        cameraRelease(fb);
      }
      if (millis() - g_recStarted >= REC_MS) {
        stopRecording();
      }
      // Lệnh STOP sớm
      if (Serial.available()) {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        if (cmd.equalsIgnoreCase("STOP")) stopRecording();
      }
      break;
    }

    case PackState::Finish:
      if (Serial.available()) {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        if (cmd.equalsIgnoreCase("RESET")) {
          g_state = PackState::Idle;
          oledShow("Pack & Check", "TAP STAFF CARD");
          slog("[FSM] IDLE");
        }
      }
      if (rfidReadUid(uid, sizeof(uid)) && rfidIsStaff(uid)) {
        g_state = PackState::Ready;
        oledShow("READY", "SCAN WAYBILL");
        slog("[FSM] READY");
        beep(1);
      }
      break;
  }
}
