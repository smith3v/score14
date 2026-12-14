# Enclosure and battery operation

Two panels, 660 mm wide · [OpenSCAD form study](score14-wedge.scad) · [iPhone USDZ preview](score14-wedge.usdz)

One panel, 330 mm wide with 20 mm end ribs · [OpenSCAD form study](score14-wedge-single.scad) · [iPhone USDZ preview](score14-wedge-single.usdz)

The single-panel concept has a near-equilateral side profile. Both slopes
are nominally 60° to the table and meet a centered 15 mm button deck.
The open base is 195 mm deep. The two-panel concept retains its 20°
rearward tilt and 120 mm base. Both frames have open, braced backs. The control caps indicate positions only. Viewing angle,
stability and button hardware clearance still need a physical mock-up.

The single-panel sketch uses 10 mm internal ribs, 20 mm end ribs and
12 mm rail stock. The assembled scoreboard must survive an accidental ball
strike, including a hit to the display face. Verify on a representative
assembly that the frame, display and board mounts stay intact and scoring
still works. Impact resistance has yet to be tested.

Mount all circuit boards behind the display. During detailed design, check
that each board can pass through an opening, a driver can reach every
fastener, and the harnesses can be connected and removed. Use the actual
boards and connectors to decide whether a rear brace needs to be removable.

## Design after the bench test

- If one panel is not readable enough in the gym, two P5 panels side by side
  give **640 × 160 mm / 128 × 32 px**. Rough enclosure size:
  **660 × 180 × 50–70 mm**. One option is four printed sections about 165 mm
  wide and two aluminum profiles. Measure the parts before printing.
- Use a lightweight ribbed PETG perimeter frame with soft corner protection
  rather than a solid, heavy back panel. Use the panel mounting holes,
  standoffs for the controller, nuts for the buttons, and strain relief for
  the harnesses. Leave service access and ventilation. A clear polycarbonate
  front guard is an option; check thickness on a mock-up.
- OpenSCAD is a candidate for parametric CAD, for example
  `hardware/enclosure/score14.scad`. Check the printer's build volume and the
  actual mounting holes and connectors first.

## Weight and external power

- Aim for **under 2 kg** with two panels, frame, controller, buttons, fasteners,
  and wiring. The power supply and power bank stay outside the enclosure and
  weight budget. Earlier 500 g and 1 kg figures were not hard limits.
- Treat the **665 g** in the [Waveshare listing](https://www.waveshare.com/product/rgb-matrix-p5-64x32.htm)
  as a catalog figure, not the measured bare-panel weight. Two at that weight
  would total 1.33 kg. A 640 × 160 × 2 mm polycarbonate sheet at about
  1.2 g/cm³ adds roughly 246 g, leaving about 420 g for everything else.
  Weigh the parts and check the slicer's estimate before printing. Keep one
  panel if it is readable enough.
- Provide one external power input. A suitable bench supply or portable
  power bank can feed it; confirm the connector, current margin, and strain
  relief after measurements. A USB-C source's advertised wattage does not
  establish its current at 5 V.

## Power and gym checks

- The panel budget is up to **4 A at 5 V / 20 W per panel**, or **8 A /
  40 W for two**, excluding the controller. Measure actual draw with large
  digits on a black background and moderate brightness. Make brightness
  adjustable and check readability, camera banding or flicker, and connectivity.
- Higher-voltage USB-C PD with a regulated 5 V DC-DC converter is only a
  candidate for the portable version. Verify supported profiles, actual
  current, margin, wiring, connectors, fusing, and heat before choosing it.
- Estimate runtime as **usable Wh ÷ measured average W**. For example,
  20,000 mAh at 3.7 V and 82% assumed efficiency is about 61 Wh, or roughly
  six hours at 10 W. Confirm with a sustained test; this is not a runtime claim.
- The initial rough estimate was one to two weekends for a functional
  prototype without a finished enclosure. CAD, printing, and field tests
  are separate.

## Bluetooth indicator and controls

Allow for the **DFRobot DFR0031-B, 30 × 22 mm**, and its connector next to
the BLE switch. Measure the actual module before placing the mounts and
LED opening. It should remain visible independently of the matrix
without dazzling the operator.

Use a removable control strip with large, high-contrast Home and Away
labels, distinct +/− controls, and a separate red reset button. Make a
full-size paper mock-up, then a small fit print based on the actual thread
and cap. Check nut engagement, rear harness clearance, and free button
travel and return before committing dimensions.
