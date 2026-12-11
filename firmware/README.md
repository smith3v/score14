# Firmware

Target: Waveshare ESP32-S3-RGB-Matrix (34422). Start with C++ and Arduino
for ESP32. Pin the core and HUB75 library versions once the manufacturer's
example runs on the target board.

Planned layout: `src/` for scoring and the button, display, and BLE adapters;
`tests/` for tests that do not require a board. Start with hardware-independent
scoring logic and the standalone prototype in the [plan](../docs/plan.md).
Check debounce, the reset hold, startup, and display stability on real hardware.
There is no build configuration yet.
