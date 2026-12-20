#include <unity.h>

#include "score14/core.hpp"

using namespace score14;

void setUp() {}
void tearDown() {}

namespace {

void score_starts_at_zero_and_sides_are_independent() {
    Controller board;
    TEST_ASSERT_EQUAL_INT(0, board.home());
    TEST_ASSERT_EQUAL_INT(0, board.away());
    TEST_ASSERT_FALSE(board.apply(Command::HomeMinus, 0));
    TEST_ASSERT_FALSE(board.apply(Command::AwayMinus, 0));
    TEST_ASSERT_TRUE(board.apply(Command::HomePlus, 1));
    TEST_ASSERT_EQUAL_INT(1, board.home());
    TEST_ASSERT_EQUAL_INT(0, board.away());
    TEST_ASSERT_TRUE(board.apply(Command::AwayPlus, 2));
    TEST_ASSERT_TRUE(board.apply(Command::AwayMinus, 3));
    TEST_ASSERT_EQUAL_INT(1, board.home());
    TEST_ASSERT_EQUAL_INT(0, board.away());
}

void score_saturates_at_two_digits() {
    Score score;
    for (int i = 0; i < 110; ++i) score.apply(Command::HomePlus);
    TEST_ASSERT_EQUAL_INT(99, score.home());
    TEST_ASSERT_EQUAL_INT(0, score.away());
    TEST_ASSERT_EQUAL_UINT8(0, score.apply(Command::HomePlus));
    TEST_ASSERT_EQUAL_UINT8(1, score.apply(Command::HomeMinus));
    TEST_ASSERT_EQUAL_INT(98, score.home());
}

void bouncing_and_holding_score_button_only_scores_once_per_press() {
    Controller board;
    board.input(0, 0);
    board.input(1, 10);
    board.input(0, 15);
    board.input(1, 20);
    board.input(1, 49);
    TEST_ASSERT_EQUAL_INT(0, board.home());
    board.input(1, 50);
    board.input(1, 1200);
    TEST_ASSERT_EQUAL_INT(1, board.home());
    TEST_ASSERT_EQUAL_INT(0, board.away());
    board.input(0, 1210);
    board.input(0, 1240);
    board.input(1, 1250);
    board.input(1, 1280);
    TEST_ASSERT_EQUAL_INT(2, board.home());
}

void independent_buttons_debounce_independently() {
    Buttons buttons;
    TEST_ASSERT_EQUAL_UINT8(0, buttons.sample(1, 10));
    TEST_ASSERT_EQUAL_UINT8(0, buttons.sample(5, 35));
    TEST_ASSERT_EQUAL_UINT8(1, buttons.sample(1, 40));
    TEST_ASSERT_EQUAL_UINT8(0, buttons.sample(5, 45));
    TEST_ASSERT_EQUAL_UINT8(4, buttons.sample(5, 75));
}

void reset_requires_a_hold_and_does_not_repeat() {
    Controller board;
    board.apply(Command::HomePlus, 0);
    board.apply(Command::AwayPlus, 0);
    board.input(16, 10);
    board.input(16, 40);
    board.input(0, 200);
    board.input(0, 230);
    TEST_ASSERT_EQUAL_INT(1, board.home());
    TEST_ASSERT_EQUAL_INT(1, board.away());
    board.input(16, 300);
    board.input(16, 330);
    board.input(16, 1299);
    TEST_ASSERT_EQUAL_INT(1, board.home());
    TEST_ASSERT_EQUAL_INT(1, board.away());
    board.input(16, 1300);
    TEST_ASSERT_EQUAL_INT(0, board.home());
    TEST_ASSERT_EQUAL_INT(0, board.away());
    board.apply(Command::HomePlus, 1301);
    board.input(16, 3000);
    TEST_ASSERT_EQUAL_INT(1, board.home());
}

void disconnect_cancels_pending_reset_and_requires_a_new_press() {
    Controller board;
    board.apply(Command::HomePlus, 0);
    board.input(16, 10);
    board.input(16, 40);
    board.clearInput();
    board.input(16, 2000);
    board.input(16, 3500);
    TEST_ASSERT_EQUAL_INT(1, board.home());
    board.input(0, 3600);
    board.input(16, 3640);
    board.input(16, 3670);
    board.input(16, 4640);
    TEST_ASSERT_EQUAL_INT(0, board.home());
}

void highlight_is_independent_and_restarts_without_hiding_score() {
    Controller board;
    Frame before;
    Frame changed;
    board.render(before, 0);
    board.apply(Command::HomePlus, 10);
    board.render(changed, 10);
    TEST_ASSERT_EQUAL_INT(1, board.home());
    TEST_ASSERT_NOT_EQUAL(before.pixels[6 * Frame::width + 19],
                          changed.pixels[6 * Frame::width + 19]);
    TEST_ASSERT_EQUAL_UINT16(before.pixels[6 * Frame::width + 51],
                            changed.pixels[6 * Frame::width + 51]);
    board.apply(Command::HomePlus, 100);
    TEST_ASSERT_EQUAL_INT(2, board.home());

    Animation pulse;
    pulse.start(1, 10);
    pulse.start(2, 20);
    pulse.start(1, 100);
    TEST_ASSERT_EQUAL_UINT8(3, pulse.highlighted(269));
    TEST_ASSERT_EQUAL_UINT8(1, pulse.highlighted(270));
    TEST_ASSERT_EQUAL_UINT8(0, pulse.highlighted(350));
}

void elapsed_time_checks_survive_clock_rollover() {
    Animation pulse;
    uint32_t nearWrap = 0xFFFFFFFAu;
    pulse.start(2, nearWrap);
    TEST_ASSERT_EQUAL_UINT8(2, pulse.highlighted(nearWrap + 249u));
    TEST_ASSERT_EQUAL_UINT8(0, pulse.highlighted(nearWrap + 250u));

    Buttons buttons;
    TEST_ASSERT_EQUAL_UINT8(0, buttons.sample(1, nearWrap));
    TEST_ASSERT_EQUAL_UINT8(0, buttons.sample(1, nearWrap + 29u));
    TEST_ASSERT_EQUAL_UINT8(1, buttons.sample(1, nearWrap + 30u));
}

uint32_t frameHash(const Frame& frame) {
    // Hash RGB565 values rather than bytes so the fixture is endian-independent.
    uint32_t hash = 2166136261u;
    for (auto pixel : frame.pixels) hash = (hash ^ pixel) * 16777619u;
    return hash;
}

void renderer_matches_reference_frames() {
    Frame frame;
    Score score;
    drawFrame(frame, score, 0);
    TEST_ASSERT_EQUAL_HEX32(0xd0246b25u, frameHash(frame));
    for (int i = 0; i < 9; ++i) score.apply(Command::HomePlus);
    for (int i = 0; i < 10; ++i) score.apply(Command::AwayPlus);
    drawFrame(frame, score, 0);
    TEST_ASSERT_EQUAL_HEX32(0x68fe79a5u, frameHash(frame));
    for (int i = 9; i < 25; ++i) score.apply(Command::HomePlus);
    for (int i = 10; i < 23; ++i) score.apply(Command::AwayPlus);
    drawFrame(frame, score, 0);
    TEST_ASSERT_EQUAL_HEX32(0xcae25265u, frameHash(frame));
}

} // namespace

int main() {
    UNITY_BEGIN();
    RUN_TEST(score_starts_at_zero_and_sides_are_independent);
    RUN_TEST(score_saturates_at_two_digits);
    RUN_TEST(bouncing_and_holding_score_button_only_scores_once_per_press);
    RUN_TEST(independent_buttons_debounce_independently);
    RUN_TEST(reset_requires_a_hold_and_does_not_repeat);
    RUN_TEST(disconnect_cancels_pending_reset_and_requires_a_new_press);
    RUN_TEST(highlight_is_independent_and_restarts_without_hiding_score);
    RUN_TEST(elapsed_time_checks_survive_clock_rollover);
    RUN_TEST(renderer_matches_reference_frames);
    return UNITY_END();
}
