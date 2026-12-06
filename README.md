# Pack & Check — Firmware Freenove ESP32-S3 CAM

## Board
- **Freenove ESP32-S3 N16R8** + camera **OV3660** (FPC)
- Arduino IDE: `ESP32S3 Dev Module` · Flash 16MB · **PSRAM OPI** · Partition **Huge APP**

## Thư viện
- `MFRC522` (RFID)
- `Adafruit SSD1306` + `Adafruit GFX` (OLED)

## Mở sketch
Mở `PackCheck.ino` trong Arduino IDE (cả thư mục `PackCheck/`).

## Wiring (jumper)

| Màu gợi ý | ESP32-S3 | Module | Chân |
|-----------|----------|--------|------|
| Cam | GPIO1 | RC522 | SDA/SS |
| Vàng | GPIO21 | RC522 | SCK |
| Xanh lá | GPIO14 | RC522 | MOSI |
| Cyan | GPIO3 | RC522 | MISO |
| Tím | GPIO46 | RC522 | RST |
| Đỏ | 3V3 | RC522 / OLED | 3V3 / VCC |
| Đen | GND | RC522 / OLED / Buzzer | GND |
| Xanh dương | GPIO41 | OLED | SDA |
| Indigo | GPIO42 | OLED | SCL |
| Vàng nhạt | GPIO45 | Buzzer | SIG |

**Không jumper:** Camera OV3660 (FPC), microSD (`CMD=38 CLK=39 DAT0=40`), UART0 `TX43/RX44`.

LED REC = GPIO2 (LED ON onboard).

## Serial (115200)
| Lệnh | Ý nghĩa |
|------|---------|
| `PACK` / `REC` | Bắt đầu đóng gói → ghi `/pack/ORD-….mjpeg` |
| `STOP` | Dừng REC sớm |
| `RESET` | Về IDLE |

## Flow
1. Cắm microSD (FAT32) vào slot board  
2. Quẹt thẻ NV UID `A1B2C3D4` → READY  
3. Đặt đơn vào khung camera · gửi `PACK`  
4. Ghi ~8 giây MJPEG lên SD → FINISH  
5. `RESET` hoặc quẹt thẻ lại  

## File tạo trên thẻ
```
/pack/ORD-2026-0042.mjpeg
```
