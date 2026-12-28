#pragma once
#if defined(MOTONAV_BOARD_175C)
#include "../../BrightnessButton.h"
BrightnessButton brightnessButton;
uint8_t requestedBrightness = 200;
#endif

void setRequestedBrightness(uint8_t value) {
#if defined(MOTONAV_BOARD_175C)
  requestedBrightness = value;
  value = brightnessButton.effective(value);
#endif
  // Share the same bus lock as the asynchronous framebuffer flush.
  if (flushDone) xSemaphoreTake(flushDone, portMAX_DELAY);
  panel->setBrightness(value);
  if (flushDone) xSemaphoreGive(flushDone);
}

void boardBrightnessInit() {
#if defined(MOTONAV_BOARD_175C)
  pinMode(BOOT_PIN, INPUT_PULLUP);
  brightnessButton.begin(digitalRead(BOOT_PIN) == LOW, millis());
#endif
}

void boardBrightnessTick() {
#if defined(MOTONAV_BOARD_175C)
  if (!powerOffPending && brightnessButton.update(digitalRead(BOOT_PIN) == LOW, millis()))
    setRequestedBrightness(requestedBrightness);
#endif
}
