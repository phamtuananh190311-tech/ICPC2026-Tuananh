#pragma once
#include "esp_camera.h"

bool cameraBegin();
camera_fb_t* cameraCapture();
void cameraRelease(camera_fb_t* fb);
