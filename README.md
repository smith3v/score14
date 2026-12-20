# Score14

A portable volleyball scoreboard built around an ESP32-S3 and a HUB75 LED
matrix. The first prototype uses physical buttons and works without a phone
or network. A standalone iOS app will later control it directly over
Bluetooth Low Energy (BLE).

| Section | Contents |
|---|---|
| [Implementation plan](docs/plan.md) | Milestones, acceptance criteria, and deferred decisions |
| [Hardware](hardware/README.md) | [Parts list](hardware/bom.md), [wiring and assembly](hardware/wiring/README.md), and [enclosure](hardware/enclosure/README.md) |
| [Firmware](firmware/README.md) | ESP32 firmware, macOS setup, preview, and host tests |
| [iOS](ios/README.md) | Xcode project and app tests |
| [AGENTS.md](AGENTS.md) | Repository guidelines |

The first firmware prototype can be built and previewed on a Mac. The
assembled scoreboard has not been validated on hardware. The Xcode project
and print-ready CAD are not yet implemented.
