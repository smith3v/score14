# Wiring and assembly v0.1

Draft bench setup. Wiring, logic levels, polarity, and current draw have not
yet been verified on assembled hardware. See the [bill of materials](../bom.md).

```mermaid
flowchart LR
  P["5 V / 3 A power bank"] -->|"POWER USB-C"| C["ESP32-S3"]
  C -->|"HUB75 to IN"| A["Panel 1"]
  A -.->|"OUT to IN, optional"| B["Panel 2"]
  C -->|"5 V / GND, VH4"| A
  C -.->|"Separate 5 V / GND pair"| B
  C -->|"U8: I2C and 3.3 V"| M["MCP23017"]
  K["Buttons and BLE switch"] --- M
  M --> L["Blue status LED"]
```

## Connecting the Waveshare MCP23017

Disconnect USB and external power before wiring. **U8** is the small four-pin
GPIO connector on the controller; the black 2×8 connector is for HUB75.
On the breadboard, holes A–E on the same numbered row are connected.
Use one side of the center gap.

![Draft I²C breadboard diagram](mcp23017-breadboard.svg)

| Controller U8 | Breadboard | Expander | Same row |
|---|---|---|---|
| Pin 1 · GPIO45 | A2 | SDA | E2 |
| Pin 2 · GPIO46 | A10 | SCL | E10 |
| Pin 3 · 3V3 | A6 | VCC | E6 |
| Pin 4 · GND | A12 | GND | E12 |

1. Use continuity to identify and label the cable wires. U8 pin 4 is the end
   pin connected to the matrix power ground terminal. From that end the order
   is GND, 3V3, GPIO46, GPIO45. Follow the expander markings. Insulate unused
   INTA and INTB ends separately.
2. Connect the wires using the table. Use male-to-male jumpers with cable
   sockets. Where a wire lacks a suitable pin, solder it to a cut jumper
   with the breadboard pin still attached. Put heat shrink on before soldering
   and cover the finished joint.
3. Fit four 1 kΩ resistors at **C2–C4, D4–D6, C6–C8, D8–D10** for a
   2 kΩ pull-up to 3.3 V per signal line. With power off, check VCC and
   GND are not shorted.
4. Connect only the controller and expander to the Mac via the programming
   USB port. Use the meter's DC voltage mode with its black probe on row 12
   (GND). Expect about 3.3 V on row 6 and about 2.8 V on idle SDA and SCL
   based on the board schematics; verify these readings on the bench.
5. GPIO46 participates in boot-mode selection. Check the board revision and
   try normal USB flashing first. If manual bootloader entry is required,
   disconnect power, temporarily bridge B10–B12, hold BOOT, and reconnect
   USB. Release BOOT once in the bootloader. After flashing, disconnect USB,
   remove the jumper, and power up again.

[Controller schematic, U8 and R59/R60](https://github.com/waveshareteam/ESP32-S3-RGB-Matrix/blob/main/hardware/schematics/ESP32-S3-RGB-Matrix-Schematics.pdf) ·
[MCP23017 board schematic, R3/R4](https://download.kamami.pl/p572848-MCP23017-IO-Expansion-Board-Schematic.pdf) ·
[ESP32-S3 boot modes, Table 4-3](https://documentation.espressif.com/esp32-s3-wroom-2_datasheet_en.pdf#page=14)

### I²C check

In Arduino IDE enable **USB CDC On Boot** and open Serial Monitor at 115200.
This diagnostic sketch scans the expander on GPIO45/46; expect `0x27` with
the factory address jumpers open. It is not the scoreboard firmware.
[Waveshare expander guide](https://www.mikrocontroller.net/attachment/614820/MCP2307_IO_Expansion_Board_User_Manual_EN.pdf)

```cpp
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire1.begin(45, 46, 100000);  // SDA, SCL, frequency in Hz
}

void loop() {
  bool found = false;
  for (uint8_t address = 0x20; address <= 0x27; ++address) {
    Wire1.beginTransmission(address);
    if (Wire1.endTransmission() == 0) {
      Serial.printf("MCP23017 address: 0x%02X\n", address);
      found = true;
    }
  }
  if (!found) {
    Serial.println("No response on GPIO45/46");
  }
  delay(2000);
}
```

## Buttons and indicator

These are proposed firmware assignments. A momentary button closes its input
to common GND. Enable the MCP23017's internal pull-ups on the PA inputs in
use. Test the first button on its own: one press must change the score once.

| MCP23017 pin | Function |
|---|---|
| PA0 / PA1 | Home + / − |
| PA2 / PA3 | Away + / − |
| PA4 | Hold to reset points |
| PA5 | Maintained OFF/ON BLE switch, added after the manual bench |
| PB0 | Blue indicator signal, added at the BLE stage |

For each of the five manual buttons, take two Whadda jumpers, cut one pin
off each, solder the stripped ends to the lugs, and insulate the joints
with heat shrink. Connect row 12 to the common ground rail and route the
five signals via separate rows to PA0–PA4. Reserve PA5 for the BLE switch.
Use the female ends of the SparkFun jumpers at module headers. If the
module arrives with bare pads, solder pigtails with male pins to those pads.
Printed button caps can cover the stock button colors.

Connect the FIT0011 lead by the module's actual markings: 3.3 V, GND,
and signal to PB0. The module has an onboard LED circuit and is active-low.
Blink during the pairing window; stay lit only with an active connection.
[DFRobot indicator datasheet](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/2219/DFR0031-B_Web.pdf)

## Panels and power

1. With power off, connect the controller HUB75 header to **IN** on the
   first panel. For two panels, run a second ribbon from the first panel's
   **OUT** to the second panel's **IN**. Side by side they give 128×32 px.
2. Give each panel a separate VH4 power harness from the controller's
   **+5V** and **GND** screw terminals. Verify polarity from the markings.
   Panel current goes through those harnesses, not the breadboard or jumpers.
3. For display testing, disconnect the Mac cable and supply 5 V through
   **POWER USB-C** from the power bank. Start at low brightness with one panel.
   A 5 V / 3 A source supplies up to 15 W for the whole setup, while two
   panels can require up to 40 W plus the controller. Connect the second
   panel with power off, limit brightness, and measure total current and
   voltage. Full brightness and a full-white test exceed this source's budget.
4. At working brightness check score readability in Stream14 test footage,
   verify the buttons, and confirm the scoreboard restarts at 0:0.

[Waveshare connection guide](https://docs.waveshare.com/ESP32-S3-RGB-Matrix/Instructions-For-Use) ·
[P5 64×32 specifications](https://www.waveshare.com/wiki/RGB-Matrix-P5-64x32)

## Moving to the Mini PCB and enclosure

After a successful bench test, move the low-voltage button, indicator, and
I²C wiring to the Mini PCB supplied in the Plusivo kit. HUB75 ribbons and
the two 5 V power branches still connect to the panels as shown above.

1. **Keep a reference.** Disconnect USB and the power bank. Photograph the
   breadboard with row numbers visible and label both ends of each lead.
   Keep the breadboard intact while building the new board. Use four more
   1 kΩ resistors from the same pack.
2. **Dry-fit before soldering.** Place the board next to the buttons and
   expander, measure any mounting holes, and route the harnesses in the open
   enclosure. Leave enough slack to unplug and remove the board before
   trimming wires.
3. **Build power and I²C.** Check which adjacent pads are connected. Replace
   breadboard row connections with short links, and provide separate 3V3 and
   GND rails. Connect GPIO45 to SDA and GPIO46 to SCL. Add a series pair of
   1 kΩ resistors from each signal to 3V3. With modules disconnected,
   measure about 2 kΩ from each signal to 3V3.
4. **Transfer the harnesses.** Move one labeled wire at a time using the
   photo and pin table. Each manual button goes from PA0–PA4 to common GND.
   The indicator uses 3V3, GND, and PB0. Keep the module connectors. If the
   manual bootloader procedure is needed, bring GPIO46 and GND out to two
   labeled insulated sockets. Bridge them temporarily as above; leave them
   open in normal operation.
5. **Repeat bench checks.** With power off, verify end-to-end continuity,
   polarity, and no short between 3V3 and GND. Then repeat voltage and I²C
   checks over USB. Test the five buttons, and the switch and indicator
   when BLE is added.
6. **Mount and retest.** Use plastic standoffs or a removable printed
   edge holder. Keep solder joints clear of fasteners and the panel back.
   Anchor the harnesses to the frame for strain relief. Check cover fit,
   wire clearance, and access to USB and other connectors before powering
   up at low brightness with one panel and then two.
