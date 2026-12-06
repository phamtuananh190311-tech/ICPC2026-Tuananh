#pragma once

enum class PackState : uint8_t {
  Idle = 0,
  Ready,
  Recording,
  Finish
};

void packBegin();
void packTick();
PackState packState();
const char* packStateName();
