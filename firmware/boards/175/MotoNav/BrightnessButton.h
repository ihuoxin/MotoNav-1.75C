#pragma once
#include <stdint.h>

// Debounced short-release toggle. A button held at boot or held >=800ms does not toggle.
class BrightnessButton {
 public:
  constexpr void begin(bool pressed, uint32_t now) {
    raw_ = stable_ = pressed;
    changed_ = now;
    armed_ = dim_ = false;
  }
  constexpr bool update(bool pressed, uint32_t now) {
    if (pressed != raw_) { raw_ = pressed; changed_ = now; }
    if (raw_ == stable_ || (uint32_t)(now - changed_) < 30) return false;
    stable_ = raw_;
    if (stable_) { pressed_ = now; armed_ = true; return false; }
    const bool toggle = armed_ && (uint32_t)(now - pressed_) < 800;
    armed_ = false;
    if (toggle) dim_ = !dim_;
    return toggle;
  }
  constexpr uint8_t effective(uint8_t requested) const { return dim_ && requested > 10 ? 10 : requested; }
 private:
  bool raw_ = false, stable_ = false, armed_ = false, dim_ = false;
  uint32_t changed_ = 0, pressed_ = 0;
};
