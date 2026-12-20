#pragma once
#include <stdint.h>

class Interlock {
 public:
  enum State { CHECK_OPEN, WAITING, VERIFYING, PULSING, DONE, INTERRUPTED };
  static constexpr uint32_t openMs = 300;
  static constexpr uint32_t wearMs = 1500;
  static constexpr uint32_t pulseMs = 350;

  State update(uint32_t now, bool head, bool buckle) {
    const bool worn = head && buckle;
    const uint32_t elapsed = now - since_;  // unsigned rollover is intentional
    switch (state_) {
      case CHECK_OPEN:
        if (head || buckle) {
          checking_ = false;
        } else if (!checking_) {
          checking_ = true;
          since_ = now;
        } else if (elapsed >= openMs) {
          state_ = WAITING;
        }
        break;
      case WAITING:
        if (worn) {
          since_ = now;
          state_ = VERIFYING;
        }
        break;
      case VERIFYING:
        if (!worn) {
          state_ = WAITING;
        } else if (elapsed >= wearMs) {
          since_ = now;
          state_ = PULSING;
        }
        break;
      case PULSING:
        if (!worn) state_ = INTERRUPTED;
        else if (elapsed >= pulseMs) state_ = DONE;
        break;
      case INTERRUPTED:
      case DONE:
        break;  // Manual reset required. No lock command exists.
    }
    return state_;
  }

 private:
  State state_ = CHECK_OPEN;
  bool checking_ = false;
  uint32_t since_ = 0;
};
