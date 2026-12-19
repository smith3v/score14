# Single-panel frame dimensions

All dimensions are in millimetres. Use the supplier dimensions below for
layout. Final cutouts, standoffs and cable clearances depend on the parts
received. Physical measurements are pending.

## Panel and electronics

| Part in the [BOM](../bom.md) | Published dimensions | What the frame must accommodate |
|---|---|---|
| Waveshare P5 panel 25848, one installed | 320 wide × 160 high × 14.8 deep | The side view gives the panel depth. Measure mounting insert locations, thread and usable depth, plus the rear projection with the HUB75 and VH4 cables seated. [Panel drawing](https://www.waveshare.com/img/devkit/accBoard/RGB-Matrix-P5-64x32/RGB-Matrix-P5-64x32-details-size.jpg) |
| Waveshare ESP32-S3 driver 34422 | 50.01 × 42.00 outline, 42.54 between the two power-terminal centres. Side view shows projections of 5.60 and 8.50 on opposite sides of the 1.60 PCB, giving 15.70 total. | The two circular features are labelled 5V and GND. Keep both terminals accessible and check the mounting method with the screw pack. Allow additional room for the USB-C plug, HUB75 connection and wiring. [Controller drawing](https://docs.waveshare.com/assets/images/ESP32-S3-RGB-Matrix-details-size-d5ed61065e3026d02eedee0b5630553c.webp) |
| Waveshare MCP23017 expander 15391 | 38 × 23 nominal board, Ø2.0 mounting holes | Locate hole centres and measure the installed height and the space to unplug the six-wire PH connector. [Waveshare manual, p. 2](https://www.mikrocontroller.net/attachment/614820/MCP2307_IO_Expansion_Board_User_Manual_EN.pdf#page=2) |
| Plusivo Mini PCB, soldered assembly | Kit lists a Mini PCB. Its dimensions are unspecified. | Measure the supplied board, available mounting holes, tallest component and longest solder joint before placing supports. [Kit contents](https://eu.robotshop.com/products/plusivo-soldering-kit-w-diagonal-wire-cutter-eu-plug/) |
| ELECFreaks EF10092 breadboard, prototype only | 83 × 55 footprint | Used during bench bring-up. The [wiring guide](../wiring/README.md) moves the assembly to the Mini PCB for installation. [Breadboard listing](https://eu.robotshop.com/products/white-solderless-prototype-pcb-board-breadboard-400-tie-points-83x55mm) |

## Controls

| Part | Published dimensions | Fit decision |
|---|---|---|
| SparkFun COM-11996 black (four) and COM-11992 red reset (one) | Family drawing shows a Ø5.77 cap, 5.75 barrel length, 9.94 nut across flats and 11.27 across corners. Cap tip to lug tip is about 27.3. | Verify barrel diameter, usable thread, washer and nut on each colour. A purchaser reported different red and black bodies. Allow room for soldered leads and a tool around the nut. [SparkFun drawing](https://cdn.sparkfun.com/datasheets/Components/Switches/com-11992.pdf) · [Part variation report](https://community.sparkfun.com/t/momentary-button-incorrect-documentation-and-image/65318) |
| SparkFun COM-09276 maintained BLE toggle, candidate | Distributor lists Ø12.20 panel cutout and M12 × 0.75 bushing | A centred cutout leaves 14.9 of deck on each side. Check washer diameter, lever sweep and body depth after switch selection. [Switch listing](https://www.digikey.com/en/products/detail/sparkfun-electronics/09276/17828024) |
| DFRobot DFR0031-B blue BLE indicator | 30 × 22 board | Orienting the 22 dimension front to back leaves 20 total within the deck footprint. Check adjacent ribs and measure LED centre, lens projection and Gravity plug clearance before cutting the opening. [DFRobot specification](https://www.dfrobot.com/product-472.html/) |

## Existing frame geometry

These are design values from the [OpenSCAD form study](score14-frame.scad).

| Feature | Model dimensions |
|---|---|
| Frame | 374 wide × 242 deep. Deck surface stands 173.2 above the base (200 × cos 30°). |
| Sloping face and bezel | 200 along the slope, 60° to the table. A centred 354 × 162 front opening lets the assembled module pass through. Bezel thickness is 2. |
| Rails, ribs and control deck | 9 × 9 perimeter rail pads, 7 × 7 diagonal braces, 10 end web width. The three centre webs use 12 × 7 pads. The front centre web is offset 34 horizontally towards the rear. Deck is 42 front to back and 2.5 thick between its perimeter rails. A full-depth, 10-wide solid web closes each upper corner into the rear rib. |
| Control centres | Across the width from frame centre, the four score buttons sit at −96, −64, +48 and +80. Reset sits at +135. All lie on the deck centreline. |

The frame clears the nominal 320 × 160 × 14.8 panel body in the OpenSCAD
intersection check. The raised deck gives 20 of face length above and below
the panel. Panel retainers, rear plugs and cable bends still need a measured
layout.

The proposed deck leaves 3.25 of the published 5.75 barrel length for the
washer and nut. Check usable thread and free button travel with both button
colours on a 2.5-thick fit sample. Check deck flex under a button press and
the frame and web joints under impact on a representative assembly.

## Front-loading interface

The 354 × 162 opening leaves 1 of nominal clearance per side around
the flat 352-wide plate and 1 at each end of the screen. The panel face
has 17 of open width per side for access to the recessed screws.

The display face is recessed 4 behind the bezel, measured normal to the
sloping face. The continuous side walls extend 34.8 back from the bezel.
The ledges extend 14 inward from each edge of the opening and are 9 deep.
The back of the plate seats on them 25.8 behind the bezel. The M3 screw centres are at x = ±170, with three rows at
42, 100 and 158 along the slope from the bottom. The plate has 3.4
clearance holes. The ledges have provisional 4.2 pockets for metal inserts.
Match the pockets to the selected inserts before printing.

## Mounting plate layout

The proposed 352 × 140 × 3 plate is parallel to the LED face, with a 4 gap
between the published panel body and the front face of the plate. The gap sets
the modelled spacer length. Verify rear panel protrusions before sizing spacers.

Measured in the model from the centre of the frame across its width and from
the bottom of the sloping face along its height, the HUB75 opening is centred at
(−105, 100) and reserved at 34 × 16. The panel power opening is centred at
(+105, 100) and reserved at 22 × 16. These are layout allowances. Locate them
from the actual connectors and allow for socket retention, plug withdrawal and
cable bend. Keep the two harnesses independently serviceable.

The controller and expander use their published board footprints for the rear
layout. The 76 × 25 Mini PCB envelope reserves space pending measurement.
The rear connector blocks represent layout space. Select the panel-mount hardware after measuring
the supplied plugs.

## Measurements for the next CAD revision

With power disconnected, record part markings/revision, instrument, resolution
and setup alongside each reading. For the panel, view the rear with the display
top up, use the lower-left rear corner as the origin, and measure rightward
and upward to each insert and connector centre. Measure depth perpendicular
to the LED face. Record the furthest point with each harness seated and the
space needed to withdraw it past a rib.

Measure the selected external power inlet's cutout, retaining hardware and
strain relief with its cable attached. Dry-fit the populated boards, controls
and harness through the intended service opening before fixing the brace
positions.
