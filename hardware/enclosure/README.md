# Enclosure and battery operation

The [OpenSCAD model](score14-frame.scad) houses one front-facing
320 × 160 mm P5 panel (64 × 32 pixels) in a 330 mm wide frame. Keep the
second panel as a spare. A future revision could mount it on the rear.

See the [frame dimensions](dimensions.md) for supplier drawings, model dimensions
and the measurements needed before placing mounts.

Both slopes are 60° to the table. The centered button deck is 42 mm deep,
2.5 mm thick and 173.2 mm above the table. The open base is 242 mm deep.
The front centre web sits behind the full-depth panel. The control caps
indicate positions only. Viewing angle, stability and button hardware
clearance still need a physical mock-up.

The form study uses 5 mm internal webs, 4 mm end webs, 7 mm rail stock
and a 2 mm front bezel. The assembled scoreboard must survive an accidental ball
strike, including a hit to the display face. Verify on a representative
assembly that the frame, display and board mounts stay intact and scoring
still works. Impact resistance has yet to be tested.

## Removable mounting plate

A single plate spans the rear of the display. The panel attaches to its front
face on spacers, and the ESP32-S3 driver, MCP23017 and soldered Mini PCB attach
to its rear face on standoffs. Two separate openings serve the HUB75 ribbon and
the VH4 panel power harness. Reserve rear access for a connector bracket and
strain relief at each opening.

The model shows the plate and provisional connector and board envelopes.
Use the actual panel inserts, mated connectors and boards to lay out the
fasteners, brackets and plate-to-frame attachment. Check whether the assembled
plate can be installed and removed or a rear brace needs to come off first.

## Design after the bench test

- Use a lightweight ribbed PETG perimeter frame with soft corner protection
  rather than a solid, heavy back panel. Use the panel mounting holes,
  standoffs for the controller, nuts for the buttons, and strain relief for
  the harnesses. Leave service access and ventilation. A clear polycarbonate
  front guard is an option; check thickness on a mock-up.
- Check the printer's build volume and measure the actual mounting holes
  and connectors before splitting the frame for printing.

## Weight and external power

- Aim for **under 2 kg** with the panel, frame, controller, buttons, fasteners,
  and wiring. The power supply and power bank stay outside the enclosure and
  weight budget. Earlier 500 g and 1 kg figures were not hard limits.
- Treat the **665 g** in the [Waveshare listing](https://www.waveshare.com/product/rgb-matrix-p5-64x32.htm)
  as a catalog figure. Weigh the bare panel and other parts and check the
  slicer's frame estimate before printing.
- Provide one external power input. A suitable bench supply or portable
  power bank can feed it; confirm the connector, current margin, and strain
  relief after measurements. A USB-C source's advertised wattage does not
  establish its current at 5 V.

## Power and gym checks

- The panel budget is up to **4 A at 5 V / 20 W**, excluding the controller. Measure actual draw with large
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
