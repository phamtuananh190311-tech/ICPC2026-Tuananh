#include "rfid_mod.h"
#include "config.h"
#include "serial_log.h"
#include <SPI.h>
#include <MFRC522.h>

static MFRC522 g_mfrc(RFID_SS, RFID_RST);

bool rfidBegin() {
  SPI.begin(RFID_SCK, RFID_MISO, RFID_MOSI, RFID_SS);
  g_mfrc.PCD_Init();
  byte v = g_mfrc.PCD_ReadRegister(g_mfrc.VersionReg);
  slogf("[RFID] RC522 ver=0x%02X", v);
  return v != 0x00 && v != 0xFF;
}

bool rfidReadUid(char* uidOut, size_t len) {
  if (!g_mfrc.PICC_IsNewCardPresent() || !g_mfrc.PICC_ReadCardSerial()) return false;
  if (len < 9) return false;
  char* p = uidOut;
  for (byte i = 0; i < g_mfrc.uid.size && (size_t)(p - uidOut) + 3 < len; i++) {
    sprintf(p, "%02X", g_mfrc.uid.uidByte[i]);
    p += 2;
  }
  *p = 0;
  g_mfrc.PICC_HaltA();
  g_mfrc.PCD_StopCrypto1();
  return true;
}

bool rfidIsStaff(const char* uid) {
  return uid && strcasecmp(uid, STAFF_UID_STR) == 0;
}
