#include "score14/core.hpp"

namespace score14 {

uint8_t Score::apply(Command command) {
    switch (command) {
    case Command::HomePlus:
        if (home_ >= maximum) return 0;
        ++home_;
        return 1;
    case Command::HomeMinus:
        if (home_ <= 0) return 0;
        --home_;
        return 1;
    case Command::AwayPlus:
        if (away_ >= maximum) return 0;
        ++away_;
        return 2;
    case Command::AwayMinus:
        if (away_ <= 0) return 0;
        --away_;
        return 2;
    case Command::Reset: {
        const uint8_t changed = (home_ != 0 ? 1 : 0) | (away_ != 0 ? 2 : 0);
        home_ = 0;
        away_ = 0;
        return changed;
    }
    }
    return 0;
}

void Animation::start(uint8_t changedSides, uint32_t nowMs) {
    expire(nowMs);
    for (int side = 0; side < 2; ++side) {
        const uint8_t bit = 1u << side;
        if ((changedSides & bit) != 0) {
            started_[side] = nowMs;
            active_ |= bit;
        }
    }
}

void Animation::expire(uint32_t nowMs) {
    active_ = highlighted(nowMs);
}

uint8_t Animation::highlighted(uint32_t nowMs) const {
    uint8_t result = 0;
    for (int side = 0; side < 2; ++side) {
        const uint8_t bit = 1u << side;
        if ((active_ & bit) != 0 && nowMs - started_[side] < durationMs) {
            result |= bit;
        }
    }
    return result;
}

bool Controller::apply(Command command, uint32_t nowMs) {
    const auto changed = score_.apply(command);
    animation_.start(changed, nowMs);
    return changed != 0;
}

void Controller::input(uint8_t rawPressed, uint32_t nowMs) {
    animation_.expire(nowMs);
    const auto actions = buttons_.sample(rawPressed, nowMs);
    if ((actions & 0x10) != 0) {
        apply(Command::Reset, nowMs);
        return;
    }
    constexpr Command commands[] = {Command::HomePlus, Command::HomeMinus,
                                    Command::AwayPlus, Command::AwayMinus};
    for (int i = 0; i < 4; ++i) {
        if ((actions & (1u << i)) != 0) apply(commands[i], nowMs);
    }
}

void Controller::render(Frame& frame, uint32_t nowMs) const {
    drawFrame(frame, score_, animation_.highlighted(nowMs));
}

} // namespace score14
