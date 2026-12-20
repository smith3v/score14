# Score14 firmware

Standalone scoreboard for one Waveshare P5 64 × 32 HUB75 panel. The target is the Waveshare ESP32-S3-RGB-Matrix with an MCP23017 button expander. It starts at 0:0 and runs without a phone or network. BLE, iOS and Dash14 are outside this first milestone.

## macOS setup

Install the Xcode Command Line Tools if `clang++ --version` does not work. Install Python with Homebrew, then run these commands from the repository root:

```sh
xcode-select --install  # once, if the tools are not already installed
brew install python@3.12
cd firmware
"$(brew --prefix python@3.12)/bin/python3.12" -m venv .venv
source .venv/bin/activate
python -m pip install --no-cache-dir -r requirements.txt
export PLATFORMIO_CORE_DIR="$PWD/.platformio"
```

Activate the virtual environment and set `PLATFORMIO_CORE_DIR` again in each new terminal before running `pio`. Homebrew installs only the Python runtime; PlatformIO is pinned in `requirements.txt` and installed into `.venv/`. The isolated `.platformio/` contains PlatformIO's toolchains, platforms, and caches; per-project builds and libraries are under `.pio/`. All three directories are ignored by Git. A network connection is needed for the initial dependency downloads. VS Code is optional.

## Run locally

```sh
pio test -e native
python preview/serve.py
```

Open <http://127.0.0.1:8765> to see the actual 64 × 32 framebuffer enlarged. Q/A scores for Home, P/L for Away, and R resets. The on-screen buttons work too. The reset shortcut bypasses the physical hold for convenience; the native tests exercise the hold separately. Stop the local server with Ctrl+C. The preview needs only Python and `clang++`; it does not need the board or a PlatformIO download.

## Build and flash

The Waveshare module has 32 MB of octal flash and 16 MB of octal PSRAM.
The PlatformIO target overrides the generic DevKitC memory settings
with `opi_opi`, selecting the Arduino OPI bootloader and SDK. It reports
the full physical flash size but uses the stock 8 MB partition layout:
the prototype needs neither additional partitions nor PSRAM allocations.

```sh
pio run -e waveshare_matrix
pio device list
pio run -e waveshare_matrix -t upload
pio device monitor -e waveshare_matrix
```

If more than one device is attached, select the programming port with `--upload-port` or `--port`, respectively. Keep the matrix disconnected from power while flashing from the Mac; the programming connection is not a panel power source. Follow the [wiring and power notes](../hardware/wiring/README.md) before connecting the panel. This firmware starts the panel at low brightness. Verify the panel type, colors, refresh stability, expander address and button wiring on the bench before using it at a match. See the [Waveshare controller guide](https://docs.waveshare.com/ESP32-S3-RGB-Matrix) for USB and bootloader details.

## Layout

- `lib/Score14Core/`: portable scoring rules, button debounce and reset timing, frame rendering and the short score-change highlight. Tests can pass explicit timestamps instead of sleeping.
- `test/native/`: Unity tests for scoring, button behavior and rendering on the Mac.
- `preview/`: keyboard and browser view driven by the portable renderer, not a second implementation.
- `src/main.cpp`: board adapter for the I²C expander and HUB75 output. The scan pins follow the Waveshare examples; I²C wiring follows the repository wiring guide.

One panel displays two digits per side, so the prototype bounds scores to 0–99. The red reset button resets current points only after a hold. Color, brightness, electrical timing and BLE are not verified by host tests.
