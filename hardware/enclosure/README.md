# Enclosure and battery operation

The [OpenSCAD model](score14-frame.scad) houses one front-facing
320 × 160 mm P5 panel (64 × 32 pixels) in a 374 mm wide frame. Keep the
second panel as a spare. A future revision could mount it on the rear.

See the [frame dimensions](dimensions.md) for supplier drawings, model dimensions
and the measurements needed before placing mounts.

Both slopes are 60° to the table. The centered button deck is 42 mm deep,
2.5 mm thick and 173.2 mm above the table. The open base is 242 mm deep.
The front centre web sits behind the full-depth panel. The control caps
indicate positions only. Viewing angle, stability and button hardware
clearance still need a physical mock-up.

The continuous front side walls join the base at the bottom. At each upper
corner, a solid web spans the full depth of the control deck and blends into
the rear rib. Cross rails run along the front and back
of the base and under both long edges of the deck. The model uses 9 mm
perimeter rail stock, 10 mm end webs, three 12 mm wide centre webs,
7 mm diagonal braces and a 2 mm front bezel.
The assembled scoreboard must survive an accidental ball
strike, including a hit to the display face. Verify on a representative
assembly that the frame, display and board mounts stay intact and scoring
still works. Impact resistance has yet to be tested.

## Removable mounting plate

A single plate spans the rear of the display. The panel attaches to its front
face on spacers, and the ESP32-S3 driver, MCP23017 and soldered Mini PCB attach
to its rear face on standoffs. Two separate openings serve the HUB75 ribbon and
the VH4 panel power harness. Reserve rear access for a connector bracket and
strain relief at each opening.

### Installing the display module

1. On the bench, attach the display and boards to the plate and connect the
   HUB75 and panel power harnesses.
2. Feed the module straight in from the front, perpendicular to the display
   face. The flat plate seats on two continuous ledges that extend inward
   from the deep side ribs. Install three M3 screws per side into metal inserts
   in the ledges. Reach the screws from the front through the gaps beside the
   display. The mounting hardware sits behind the display face, leaving the
   front available for a future protective screen.
3. Through the open rear, plug in the frame-mounted buttons and the BLE
   indicator when fitted. Keep these harnesses on the frame side until the
   module is seated. For removal, disconnect the harnesses from the rear before
   backing out the six screws and pulling the module forward.

The model shows the screw seats and provisional connector and board envelopes.
Confirm the insert fit, screw length, clamp load, actual board mounts and
plug access on a physical mock-up. Test repeated insertion and removal and
check the mounts after an impact test.

### Space for a future front guard

The display face sits 4 mm behind the bezel, measured perpendicular to
the sloping face. This is the nominal space for an acrylic guard and an
air gap. Check the installed display height and guard deflection before
choosing the sheet thickness and locating its retainers.

## Design after the bench test

- Use a lightweight ribbed PETG perimeter frame with soft corner protection
  rather than a solid, heavy back panel. Use the panel mounting holes,
  standoffs for the controller, nuts for the buttons, and strain relief for
  the harnesses. Leave service access and ventilation.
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
