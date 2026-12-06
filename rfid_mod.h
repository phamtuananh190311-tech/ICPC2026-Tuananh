#pragma once
#include <Arduino.h>

bool rfidBegin();
/** Trả true nếu đọc được UID; uidOut dạng "AABBCCDD" */
bool rfidReadUid(char* uidOut, size_t len);
bool rfidIsStaff(const char* uid);
