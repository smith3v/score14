#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <Wire.h>

#include "score14/core.hpp"

namespace {
constexpr uint8_t expanderAddress = 0x27;
constexpr uint8_t directionA = 0x00;
constexpr uint8_t pullupA = 0x0c;
constexpr uint8_t gpioA = 0x12;
constexpr uint8_t buttonMask = 0x1f;
constexpr uint8_t benchBrightness = 24;
constexpr uint32_t redrawIntervalMs = 16;

score14::Controller controller;
score14::Frame frame;
// Waveshare controller HUB75 pin map, with E unused on the 1/16-scan panel.
HUB75_I2S_CFG::i2s_pins pins{4, 5, 6, 7, 15, 16, 18, 8, 3, 42, -1, 40, 2, 41};
MatrixPanel_I2S_DMA panel(HUB75_I2S_CFG(frame.width, frame.height, 1, pins));
bool panelReady = false;
bool expanderReady = false;
uint32_t lastDraw = 0;
uint32_t lastExpanderAttempt = 0;

bool writeExpander(uint8_t address, uint8_t value) {
    Wire1.beginTransmission(expanderAddress);
    Wire1.write(address);
    Wire1.write(value);
    return Wire1.endTransmission() == 0;
}

bool readButtons(uint8_t& pressed) {
    Wire1.beginTransmission(expanderAddress);
    Wire1.write(gpioA);
    if (Wire1.endTransmission(false) != 0 ||
        Wire1.requestFrom(expanderAddress, uint8_t{1}) != 1) {
        return false;
    }
    pressed = static_cast<uint8_t>(~Wire1.read()) & buttonMask;
    return true;
}

void draw(uint32_t now) {
    controller.render(frame, now);
    for (int y = 0; y < frame.height; ++y) {
        for (int x = 0; x < frame.width; ++x) {
            panel.drawPixel(x, y, frame.pixels[y * frame.width + x]);
        }
    }
}

void initializeExpander(uint32_t now) {
    lastExpanderAttempt = now;
    expanderReady = writeExpander(directionA, 0xff) &&
                    writeExpander(pullupA, buttonMask);
    if (!expanderReady) {
        Serial.println("MCP23017 unavailable; check U8 wiring and address 0x27.");
    }
}
}  // namespace

void setup() {
    Serial.begin(115200);
    Wire1.begin(45, 46, 100000);
    controller.clearInput();
    initializeExpander(millis());
    panelReady = panel.begin();
    if (panelReady) {
        panel.setBrightness8(benchBrightness);
        draw(millis());
    } else {
        Serial.println("HUB75 driver failed to initialize.");
    }
}

void loop() {
    const uint32_t now = millis();
    if (!expanderReady && now - lastExpanderAttempt >= 1000) {
        initializeExpander(now);
    }
    uint8_t pressed = 0;
    if (expanderReady) {
        if (readButtons(pressed)) {
            controller.input(pressed, now);
        } else {
            controller.clearInput();
            expanderReady = false;
            lastExpanderAttempt = now;
            Serial.println("MCP23017 read failed; holding the current score.");
        }
    }
    if (panelReady && now - lastDraw >= redrawIntervalMs) {
        draw(now);
        lastDraw = now;
    }
    delay(2);
}
