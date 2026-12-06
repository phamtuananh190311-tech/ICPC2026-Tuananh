#pragma once
/**
 * Freenove ESP32-S3 N16R8 Camera (OV3660)
 * Pinout khớp sơ đồ board — CAM/SD onboard, ngoại vi jumper.
 */

// —— Camera OV3660 (FPC, không jumper) ——
#define PWDN_GPIO_NUM     -1
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM     15
#define SIOD_GPIO_NUM     4
#define SIOC_GPIO_NUM     5
#define Y9_GPIO_NUM       16
#define Y8_GPIO_NUM       17
#define Y7_GPIO_NUM       18
#define Y6_GPIO_NUM       8
#define Y5_GPIO_NUM       9
#define Y4_GPIO_NUM       10
#define Y3_GPIO_NUM       11
#define Y2_GPIO_NUM       12
#define VSYNC_GPIO_NUM    6
#define HREF_GPIO_NUM     7
#define PCLK_GPIO_NUM     13

// —— microSD 1-bit (slot onboard) ——
// CMD=38  CLK=39  DAT0=40  → SD_MMC.begin("/sdcard", true)

// —— UART0 USB-Serial ——
#define SERIAL_BAUD       115200

// —— Ngoại vi Pack & Check ——
#define RFID_SS           1
#define RFID_SCK          21
#define RFID_MOSI         14
#define RFID_MISO         3
#define RFID_RST          46

#define OLED_SDA          41
#define OLED_SCL          42
#define OLED_ADDR         0x3C

#define BUZZER_PIN        45
#define LED_REC_PIN       2    // LED ON onboard
#define LED_OK_PIN        48   // WS2812 (dùng digital đơn giản nếu không lib)

// —— Thẻ nhân viên demo ——
#define STAFF_UID_STR     "A1B2C3D4"

// —— Đường dẫn video trên SD ——
#define SD_MOUNT          "/sdcard"
#define PACK_DIR          "/pack"
