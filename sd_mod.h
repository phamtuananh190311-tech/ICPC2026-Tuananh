#pragma once
#include <Arduino.h>

bool sdBegin();
bool sdStartVideo(const char* orderId, char* outPath, size_t outLen);
bool sdWriteFrame(const uint8_t* data, size_t len);
size_t sdStopVideo();
bool sdListPack();
