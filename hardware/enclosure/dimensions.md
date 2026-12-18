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
| SparkFun COM-09276 maintained BLE toggle, candidate | Distributor lists Ø12.20 panel cutout and M12 × 0.75 bushing | A centred cutout leaves only 1.4 of deck on each side. Check washer diameter, lever sweep and body depth after switch selection. [Switch listing](https://www.digikey.com/en/products/detail/sparkfun-electronics/09276/17828024) |
| DFRobot DFR0031-B blue BLE indicator | 30 × 22 board | Even its shorter side exceeds the 15-deep deck. Locate the board below or beside the strip and measure LED centre, lens projection and Gravity plug clearance before cutting the opening. [DFRobot specification](https://www.dfrobot.com/product-472.html/) |

## Existing frame geometry

These are design values from the [OpenSCAD form study](score14-frame.scad).

| Feature | Model dimensions |
|---|---|
| Frame | 330 wide × 195 deep. Deck surface stands 155.9 above the base (180 × cos 30°). |
| Sloping face and bezel | 180 along the slope, 60° to the table. The 320 × 160 aperture leaves 5 per side and 10 at each end of the slope before clipping. Bezel thickness is 3. |
| Rails, ribs and control deck | 12 rail stock, 10 centre rib, 20 end ribs. Deck is 15 front to back and 12 thick. |
| Control centres | Across the width from frame centre, the four score buttons sit at −96, −64, +48 and +80. Reset sits at +135. All lie on the deck centreline. |

The panel proxy is 4 deep, so the supplier side view adds **10.8** before
accounting for plugged cables. The aperture also matches the nominal panel
outline exactly. Establish the seat, retaining overlap and assembly clearance
from the actual panel and the position of the outermost LEDs.

The **12-thick deck exceeds the 5.75 button barrel length** even before fitting
the washer and nut. Size the removable control strip or a local recess using
both button samples, then check nut engagement and free travel on a fit print.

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
