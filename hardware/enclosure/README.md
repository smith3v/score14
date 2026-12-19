# Enclosure

The [OpenSCAD model](score14-frame.scad) shows the frame and removable display
module. The display is recessed to leave room for a future clear guard.

## Key dimensions

| Feature | Nominal size (mm) |
| --- | --- |
| Frame (width × depth × height to deck) | 374 × 242 × 173.2 |
| Front opening | 354 × 162 |
| Display | 320 × 160 × 14.8 |
| Mounting plate | 352 × 140 × 3 |
| Display recess behind bezel | 4 |
| Control deck (depth × thickness) | 42 × 2.5 |

See the [dimension reference](dimensions.md) for component and mounting details.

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
