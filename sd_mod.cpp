#include "sd_mod.h"
#include "config.h"
#include "serial_log.h"
#include "FS.h"
#include "SD_MMC.h"

static File g_video;
static bool g_rec = false;
static char g_path[64];

bool sdBegin() {
  // 1-bit mode trên Freenove S3 CAM (CMD38/CLK39/DAT0=40)
  if (!SD_MMC.begin(SD_MOUNT, true)) {
    slog("[SD] mount FAIL — kiểm tra thẻ / format FAT32");
    return false;
  }
  uint8_t t = SD_MMC.cardType();
  if (t == CARD_NONE) {
    slog("[SD] không thấy thẻ");
    return false;
  }
  slogf("[SD] OK type=%u size=%lluMB", t, SD_MMC.cardSize() / (1024ULL * 1024ULL));
  if (!SD_MMC.exists(PACK_DIR)) {
    SD_MMC.mkdir(PACK_DIR);
    slog("[SD] mkdir " PACK_DIR);
  }
  return true;
}

bool sdStartVideo(const char* orderId, char* outPath, size_t outLen) {
  if (g_rec) sdStopVideo();
  snprintf(g_path, sizeof(g_path), PACK_DIR "/%s.mjpeg", orderId);
  g_video = SD_MMC.open(g_path, FILE_WRITE);
  if (!g_video) {
    slogf("[SD] open FAIL %s", g_path);
    return false;
  }
  g_rec = true;
  if (outPath && outLen) strncpy(outPath, g_path, outLen - 1);
  slogf("[SD] REC → %s%s", SD_MOUNT, g_path);
  return true;
}

bool sdWriteFrame(const uint8_t* data, size_t len) {
  if (!g_rec || !g_video) return false;
  size_t n = g_video.write(data, len);
  return n == len;
}

size_t sdStopVideo() {
  if (!g_rec) return 0;
  size_t sz = g_video.size();
  g_video.flush();
  g_video.close();
  g_rec = false;
  slogf("[SD] closed %s (%u bytes)", g_path, (unsigned)sz);
  return sz;
}

bool sdListPack() {
  File root = SD_MMC.open(PACK_DIR);
  if (!root || !root.isDirectory()) return false;
  slog("[SD] ls " PACK_DIR);
  File f = root.openNextFile();
  while (f) {
    slogf("  %s  %u", f.name(), (unsigned)f.size());
    f = root.openNextFile();
  }
  return true;
}
