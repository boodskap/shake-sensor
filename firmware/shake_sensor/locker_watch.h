// Tells handling from a single bump, without any Arduino code, so that it can be tested on a
// computer. It is asked about once a second whether something moved since the last time.
#pragma once
#include <stdint.h>

constexpr int MOVES_NEEDED = 3;             // moved in this many looks ...
constexpr uint32_t MOVES_WITHIN_MS = 10000; // ... within this time: somebody is handling it
constexpr uint32_t SETTLE_MS = 60000;       // time to put it in its place after power-up or charging

// How far two readings in a row have to differ, in steps of the accelerometer's wake-up limit, for
// a sensitivity of 1 to 10. One step is 1/64 of its 2 g range.
inline uint8_t wakeSteps(int32_t sensitivity) {
  static const uint8_t steps[10] = {32, 24, 16, 12, 8, 6, 4, 3, 2, 1};
  return steps[sensitivity < 1 ? 0 : sensitivity > 10 ? 9 : sensitivity - 1];
}

class LockerWatch {
 public:
  bool disturbed() const { return disturbed_; }
  uint16_t times() const { return times_; }  // how often it was disturbed since it was switched on

  // Nothing counts for a while: it is being put in place.
  void settle(uint32_t now) {
    settling_ = true;
    settleFrom_ = now;
    seen_ = 0;
  }

  void look(bool moved, uint32_t now, uint32_t holdMs) {
    if (settling_ && now - settleFrom_ >= SETTLE_MS) settling_ = false;
    if (moved && !settling_) {
      lastMove_ = now;
      if (!disturbed_ && handled(now)) {
        disturbed_ = true;
        told_ = false;
        times_++;
      }
    }
    // A yes that nobody has heard yet is kept, however long that takes.
    if (disturbed_ && told_ && now - lastMove_ >= holdMs) {
      disturbed_ = false;
      seen_ = 0;
    }
  }

  // The report with this many disturbances in it has arrived.
  void heard(bool saidDisturbed, uint16_t saidTimes) {
    if (saidDisturbed && saidTimes == times_) told_ = true;
  }

 private:
  // Notes this movement, and says whether there were enough of them close together.
  bool handled(uint32_t now) {
    for (int i = MOVES_NEEDED - 1; i > 0; i--) moves_[i] = moves_[i - 1];
    moves_[0] = now;
    if (seen_ < MOVES_NEEDED) seen_++;
    return seen_ == MOVES_NEEDED && now - moves_[MOVES_NEEDED - 1] <= MOVES_WITHIN_MS;
  }

  uint32_t moves_[MOVES_NEEDED] = {};  // the last movements, newest first
  int seen_ = 0;
  uint32_t lastMove_ = 0, settleFrom_ = 0;
  uint16_t times_ = 0;
  bool disturbed_ = false, told_ = true, settling_ = false;
};
