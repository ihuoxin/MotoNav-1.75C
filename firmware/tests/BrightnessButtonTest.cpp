#include "../boards/175/MotoNav/BrightnessButton.h"
constexpr bool scenarios() {
  BrightnessButton b;
  b.begin(false, 0);
  if (b.effective(200) != 200) return false;
  // Press bounce must not toggle; one debounced release toggles once.
  if (b.update(true, 10) || b.update(false, 15) || b.update(true, 20) || b.update(true, 50)) return false;
  if (b.update(false, 90) || !b.update(false, 120) || b.update(false, 200)) return false;
  if (b.effective(200) != 10 || b.effective(5) != 5 || b.effective(180) != 10) return false;
  b.update(true, 210); b.update(true, 240); b.update(false, 300);
  if (!b.update(false, 330) || b.effective(180) != 180) return false;
  // Long holds do not toggle.
  b.update(true, 400); b.update(true, 430); b.update(false, 1300);
  if (b.update(false, 1330) || b.effective(180) != 180) return false;
  // Boot held low is ignored until the next complete press/release.
  b.begin(true, 0);
  b.update(false, 100);
  if (b.update(false, 130) || b.effective(200) != 200) return false;
  // Unsigned time arithmetic remains valid across millis() wrap.
  b.begin(false, 0xffffff80u);
  b.update(true, 0xffffff90u); b.update(true, 0xffffffb0u);
  b.update(false, 0xfffffff0u);
  return b.update(false, 0x10u) && b.effective(200) == 10;
}
static_assert(scenarios(), "BOOT debounce, hold, restore and timer-wrap behavior");
int main() { return scenarios() ? 0 : 1; }
