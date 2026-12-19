# Enclosure

The [OpenSCAD model](score14-frame.scad) shows the frame and removable display
module. The display is recessed to leave room for a future clear guard.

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

Component references for fit checks are the [display drawing](https://www.waveshare.com/img/devkit/accBoard/RGB-Matrix-P5-64x32/RGB-Matrix-P5-64x32-details-size.jpg),
[controller drawing](https://docs.waveshare.com/assets/images/ESP32-S3-RGB-Matrix-details-size-d5ed61065e3026d02eedee0b5630553c.webp),
[expander manual](https://www.waveshare.com/wiki/MCP23017_IO_Expansion_Board)
and [button drawing](https://cdn.sparkfun.com/datasheets/Components/Switches/com-11992.pdf).
