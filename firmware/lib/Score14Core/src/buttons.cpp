#include "score14/core.hpp"

namespace score14 {

void Buttons::clear() {
    *this = Buttons{};
    blocked_ = 0x1f; // Require a release after a transport interruption.
}

uint8_t Buttons::sample(uint8_t rawPressed, uint32_t nowMs) {
    constexpr uint8_t reset = 1u << 4;
    blocked_ &= rawPressed;
    rawPressed &= static_cast<uint8_t>(~blocked_);
    uint8_t actions = 0;
    for (int i = 0; i < 5; ++i) {
        const uint8_t bit = 1u << i;
        if (((rawPressed ^ raw_) & bit) != 0) {
            changedAt_[i] = nowMs;
        }
        if (((rawPressed ^ stable_) & bit) == 0 ||
            nowMs - changedAt_[i] < debounceMs) {
            continue;
        }
        stable_ ^= bit;
        if (bit == reset) {
            resetSent_ = false;
            if ((stable_ & reset) != 0) {
                resetPressedAt_ = changedAt_[i];
            }
        } else if ((stable_ & bit) != 0) {
            actions |= bit;
        }
    }
    raw_ = rawPressed;
    if ((stable_ & rawPressed & reset) != 0 && !resetSent_ &&
        nowMs - resetPressedAt_ >= resetHoldMs) {
        resetSent_ = true;
        actions |= reset;
    }
    return actions;
}

} // namespace score14
