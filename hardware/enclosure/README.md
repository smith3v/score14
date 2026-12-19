# Enclosure

The [OpenSCAD model](score14-frame.scad) shows the frame and removable display
module. The display is recessed to leave room for a future clear guard.

## Component dimensions

Catalogue values in millimetres. Confirm fit when the parts arrive.

| Component | Mounting dimensions (mm) |
| --- | --- |
| [Waveshare P5 display 25848](https://www.waveshare.com/img/devkit/accBoard/RGB-Matrix-P5-64x32/RGB-Matrix-P5-64x32-details-size.jpg) | 320 × 160 × 14.8 body |
| [Waveshare ESP32-S3 driver 34422](https://docs.waveshare.com/assets/images/ESP32-S3-RGB-Matrix-details-size-d5ed61065e3026d02eedee0b5630553c.webp) | 50.01 × 42 outline, 15.7 total depth, 42.54 between power terminal centres |
| [Waveshare MCP23017 15391](https://www.mikrocontroller.net/attachment/614820/MCP2307_IO_Expansion_Board_User_Manual_EN.pdf#page=2) | 38 × 23 board, Ø2 mounting holes |
| [SparkFun score and reset buttons](https://cdn.sparkfun.com/datasheets/Components/Switches/com-11992.pdf) | 5.75 barrel length, 9.94 nut across flats, 27.3 tip to solder lug |
| [DFRobot DFR0031-B BLE indicator](https://www.dfrobot.com/product-472.html/) | 30 × 22 board |
| Plusivo Mini PCB | Measure the supplied board and populated height |

The button figures come from the family drawing. Check both colours before
drilling. See the [frame dimensions](dimensions.md) for the enclosure geometry.

## Assembly

1. Attach the display to the front of the mounting plate and the boards to the
   back. Connect the HUB75 ribbon and panel power harness.
2. Slide the module in from the front until the plate rests on the side ledges.
   Secure it with six M3 screws into metal inserts.
3. From the rear, connect the frame-mounted buttons and the BLE indicator when
   fitted. Disconnect these leads before pulling the module out for service.

## Before printing

- Measure the display inserts, board mounts and mated connectors. Check cable
  bends, strain relief and tool access with the module installed.
- Fit-test the buttons and check that they move freely with the washers and
  nuts installed.
- For a front guard, check clearance to the display with the guard deflected.

The CAD check covers module insertion and screwdriver access. On a physical
prototype, verify repeated removal, stability and continued scoring after an
accidental ball strike. Aim for an assembled weight under 2 kg with the power
source external. Follow the [wiring guide](../wiring/README.md) for power and
the [test plan](../../docs/plan.md) for bench and gym checks.
