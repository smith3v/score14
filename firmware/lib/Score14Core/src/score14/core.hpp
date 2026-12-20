#ifndef SCORE14_CORE_HPP
#define SCORE14_CORE_HPP

#include <array>
#include <cstdint>

namespace score14 {

enum class Command { HomePlus, HomeMinus, AwayPlus, AwayMinus, Reset };

class Score {
public:
    static constexpr int maximum = 99;
    int home() const { return home_; }
    int away() const { return away_; }

    // Returns the bit mask of sides actually changed: bit 0 Home, bit 1 Away.
    uint8_t apply(Command command);

private:
    int home_ = 0;
    int away_ = 0;
};

class Animation {
public:
    static constexpr uint32_t durationMs = 250;

    void start(uint8_t changedSides, uint32_t nowMs);
    void expire(uint32_t nowMs);
    uint8_t highlighted(uint32_t nowMs) const;

private:
    uint32_t started_[2] = {};
    uint8_t active_ = 0;
};

struct Frame {
    static constexpr int width = 64;
    static constexpr int height = 32;
    std::array<uint16_t, width * height> pixels = {};
};

// Render a complete RGB565 frame; no panel or wall-clock dependencies.
void drawFrame(Frame& frame, const Score& score, uint8_t highlightedSides);

class Buttons {
public:
    static constexpr uint32_t debounceMs = 30;
    static constexpr uint32_t resetHoldMs = 1000;

    // Active-high software mask for PA0–PA4. Returns one-shot action bits.
    uint8_t sample(uint8_t rawPressed, uint32_t nowMs);
    void clear();

private:
    uint32_t changedAt_[5] = {};
    uint32_t resetPressedAt_ = 0;
    uint8_t raw_ = 0;
    uint8_t stable_ = 0;
    bool resetSent_ = false;
    uint8_t blocked_ = 0;
};

class Controller {
public:
    int home() const { return score_.home(); }
    int away() const { return score_.away(); }
    bool apply(Command command, uint32_t nowMs);
    void input(uint8_t rawPressed, uint32_t nowMs);
    void clearInput() { buttons_.clear(); }
    void render(Frame& frame, uint32_t nowMs) const;

private:
    Score score_;
    Animation animation_;
    Buttons buttons_;
};

} // namespace score14

#endif
