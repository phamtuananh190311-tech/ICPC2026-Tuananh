#pragma once
#include <Arduino.h>
#include <stdarg.h>

inline void slog(const char* msg) {
  Serial.print("[");
  Serial.print(millis() / 1000.0, 1);
  Serial.print("s] ");
  Serial.println(msg);
}

inline void slogf(const char* fmt, ...) {
  char buf[160];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  slog(buf);
}
