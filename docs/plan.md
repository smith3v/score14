# Implementation plan

## 1. Standalone manual prototype (v0.1)

1. Verify kit contents, connectors, and polarity against the
   [parts list](../hardware/bom.md) and [wiring guide](../hardware/wiring/README.md).
2. Bring up one P5 panel at low brightness using the Waveshare example.
   Do not power the panel from the Mac. Check the I²C bus and the first
   button separately.
3. Implement local scoring: boot at 0:0, four independent Home +/−
   and Away +/− buttons, and no negative scores. Holding the red reset
   button clears both current point totals for a new set; a short press
   does nothing. No automatic set wins are needed.
4. Test scoring logic on the Mac. On the bench, verify one step per
   press, the guarded reset, restart at 0:0, display stability, and
   peak power draw. In the gym, check readability at 10–20 m and
   look for banding or flicker on camera.
5. Design the single-panel
   [enclosure](../hardware/enclosure/README.md) from measured dimensions.

Done when the board boots and can keep score without an app, BLE, the
Internet, or Dash14.

## 2. Score14 app and direct BLE

These rules describe the first phone-controlled milestone. The later
Remote14 milestone adds an optional bidirectional session.

- Use large Home +/− and Away +/− controls on the scorekeeper's iPhone.
  Team names and Internet access are not required. Update the phone
  immediately and send a full score snapshot directly to the board.
  The phone recording the match is not part of this path.
- A maintained OFF/ON switch controls BLE, not power. OFF disables BLE
  and leaves manual scoring available. An intentional OFF → ON transition
  opens a short pairing window (about a minute). Do not open it automatically
  at boot with the switch already ON or after a disconnect.
- Display a six-digit passkey on the board for the iPhone system prompt.
  Require standard authenticated BLE encryption before accepting writes.
  Remember multiple paired phones, but allow only one selected phone to
  change scores during a match. A brief disconnect does not transfer control.
  Verify the exact pairing and selection flow on hardware.
- The separate blue LED blinks during pairing, stays lit while the active
  phone is connected, and is off otherwise. Signal stale score data separately.
- A fresh snapshot from the active phone takes precedence. On connection loss,
  retain the last score and indicate that the connection was lost; the operator
  can switch BLE OFF for manual scoring. On reconnect, accept a fresh snapshot
  if there were no manual edits. Resolve divergent totals explicitly.
  Duplicate or late packets must not roll the score back. A session ID and
  revision number are candidates. Do not send manual changes back automatically.
  Packet format and resend cadence are not yet decided.

## 3. Remote14 and bidirectional BLE

The [Remote14 design](remote14.md) extends the same one-controller rule to
a handheld remote. Score14 reports linked button events and renders full
snapshots. Remote14 coordinates both inputs and handles any Dash14 traffic.
The board remains independently usable with BLE off.

Done when a press on either device updates both displays exactly once, a
lost link is visible, and manual changes survive until the operator resolves
a conflict. Verify both the offline Home/Away counter and a linked match.
Publish shared protocol fixtures when the wire format is agreed.
