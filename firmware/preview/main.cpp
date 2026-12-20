#include <chrono>
#include <iostream>

#include "score14/core.hpp"

int main() {
    using namespace std::chrono;
    const auto start = steady_clock::now();
    score14::Controller controller;
    score14::Frame frame;

    // 0 redraws; 1–5 match the buttons in the preview UI.
    for (int input; std::cin >> input;) {
        const auto now = static_cast<uint32_t>(
            duration_cast<milliseconds>(steady_clock::now() - start).count());
        using score14::Command;
        switch (input) {
            case 1: controller.apply(Command::HomePlus, now); break;
            case 2: controller.apply(Command::HomeMinus, now); break;
            case 3: controller.apply(Command::AwayPlus, now); break;
            case 4: controller.apply(Command::AwayMinus, now); break;
            case 5: controller.apply(Command::Reset, now); break;
            default: break;
        }
        controller.render(frame, now);
        for (const auto pixel : frame.pixels) {
            const char rgb[] = {
                static_cast<char>(((pixel >> 11) & 31) * 255 / 31),
                static_cast<char>(((pixel >> 5) & 63) * 255 / 63),
                static_cast<char>((pixel & 31) * 255 / 31),
            };
            std::cout.write(rgb, sizeof(rgb));
        }
        std::cout.flush();
    }
}
