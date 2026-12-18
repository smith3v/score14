# Score14 bill of materials

**RobotShop EU reference basket, December 9, 2026: €150.82 including VAT,
excluding shipping.** Electronics and assembly: €106.11; tools and supplies:
€44.71. The basket includes the earlier design with two red buttons. It is
not an order or a current quote. Several items are special-order or awaiting
stock. Shipping cost and lead time depend on the basket and destination.
[RobotShop EU shipping policy](https://eu.robotshop.com/policies/shipping-policy)

## Electronics and assembly

| Item | Qty | Unit price | Total |
|---|---:|---:|---:|
| [Waveshare ESP32-S3-RGB-Matrix 34422](https://eu.robotshop.com/products/waveshare-esp32-s3-rgb-led-matrix-driver-board-w-dual-microphones-ai-voice-wi-fi-bluetooth-5-24-ghz) | 1 | €27.49 | €27.49 |
| [Waveshare MCP23017 15391](https://eu.robotshop.com/products/waveshare-mcp23017-io-expansion-board-expands-16-i-o-pins) | 1 | €6.59 | €6.59 |
| [Waveshare P5 64×32, 320 × 160 mm, 25848](https://eu.robotshop.com/products/waveshare-rgb-full-color-led-matrix-panel-5mm-pitch-6432-pixels-adjustable-brightness) | 2 | €24.19 | €48.38 |
| [SparkFun COM-11996 black momentary button, solder lugs](https://eu.robotshop.com/products/momentary-button-panel-mount-black) | 4 | €1.38 | €5.52 |
| [SparkFun COM-11992 red momentary button, solder lugs (second one was for the earlier BLE design)](https://eu.robotshop.com/products/sparkfun-momentary-button-panel-mount-red) | 2 | €1.38 | €2.76 |
| [DFRobot Gravity DFR0031-B blue indicator](https://eu.robotshop.com/products/dfrobot-gravity-digital-piranha-led-module-blue) | 1 | €2.86 | €2.86 |
| [ELECFreaks EF10092 400-point solderless breadboard](https://eu.robotshop.com/products/white-solderless-prototype-pcb-board-breadboard-400-tie-points-83x55mm) | 1 | €2.18 | €2.18 |
| [SparkFun PRT-14492, 20 × 1 kΩ resistors](https://eu.robotshop.com/products/resistor-1k-ohm-1-4-watt-pth-20pk) | 1 | €1.38 | €1.38 |
| [Whadda WPA413, 40 male-to-male jumpers, 30 cm](https://eu.robotshop.com/products/40-pins-30-cm-male-to-male-jumper-wire-flat-cable) | 1 | €5.93 | €5.93 |
| [SparkFun PRT-12794, 20 male-to-female jumpers, 15 cm](https://eu.robotshop.com/products/jumper-wires-6-m-f-pack-of-20) | 1 | €3.02 | €3.02 |

## Tools and supplies

| Item | Qty | Unit price | Total |
|---|---:|---:|---:|
| [Plusivo 60 W soldering kit, 230 V EU plug](https://eu.robotshop.com/products/plusivo-soldering-kit-w-diagonal-wire-cutter-eu-plug) | 1 | €26.02 | €26.02 |
| [Plusivo digital multimeter with probes](https://eu.robotshop.com/products/plusivo-digital-multimeter-kit-w-test-probes) | 1 | €18.69 | €18.69 |

The soldering kit includes a stand, solder, side cutters, a small wire stripper,
22 AWG wire, and heat-shrink tubing. Use the multimeter for continuity and DC
voltage checks. Use an existing data-capable USB-C cable for flashing; the
first display test uses an existing 5 V / 3 A power bank.

## Supplied cables

| Source | Cable | Connection |
|---|---|---|
| 34422 controller | 1 × SH 1.0 mm, four wires, about 10 cm | U8 GPIO header to breadboard |
| 15391 expander | 1 × PH 2.0 mm, six wires, 20 cm | Four wires to breadboard; INTA and INTB remain disconnected |
| Two 25848 panels | 2 × HUB75 IDC 2×8 ribbons and one expected VH4 harness per panel | Daisy-chain data; power the panels in parallel |
| DFR0031-B indicator | 1 × three-wire Gravity FIT0011 | Signal, 3.3 V, and GND |

RobotShop lists the 16-pin ribbon explicitly but groups other accessories
together. The kit photo shows a power harness. Confirm that each panel includes
a VH4 harness with suitable terminals for the controller's M3 screws before
ordering; the listing does not specify the terminals.
[Waveshare panel kit](https://www.waveshare.com/rgb-matrix-p5-64x32.htm) ·
[Kit photo, page 2](https://opencoursehub.cs.sfu.ca/bfraser/grav-cms/cmpt433/links/files/2025-student-howtos/RGB_Matrix_P5_64x32.pdf#page=2)

## Before ordering

- The manual bench needs only one panel and one red button. The second panel
  is a spare for possible later use on the reverse side. The blue indicator
  and toggle are for the BLE stage.
- Replace the second red button in the reference basket with a maintained
  OFF/ON switch. [SparkFun COM-09276 / RB-Spa-262](https://eu.robotshop.com/products/on-off-toggle-switch)
  is an unselected candidate, not included in the total. Check terminal fit
  and reliable operation at the 3.3 V logic input.
- Check lead time for the full basket. A single backordered item may delay it.
  Verify cable connectors, panel power harnesses, and polarity.
- Do not use signal jumpers for matrix power. See the
  [wiring guide](wiring/README.md).
