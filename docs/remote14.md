# Score14 with a linked Remote14

**Design for a later milestone.** The [manual prototype](plan.md) remains
independent. [Remote14](https://github.com/smith3v/remote14) is a handheld
controller. It can run a Home/Away counter or control a planned Dash14 match.
Score14 needs no Wi-Fi, server URL, Telegram credentials or phone in either
case. The streaming phone stays outside the scoring path.

## Who changes the score?

| Board state | Button behavior | Display |
| --- | --- | --- |
| Manual, BLE off | Apply Home/Away +/− locally. Hold reset to clear both totals. | Local totals, starting at zero on cold boot. |
| Linked to Remote14 | Send one event per debounced press. The remote orders presses with touchscreen actions. | Latest accepted coordinator snapshot. |
| Link interrupted | Block linked input with visible feedback. Switch BLE off explicitly to resume manual scoring. | Keep the last totals and show stale status. |
| Manual scores diverged | Pause automatic replacement until the operator chooses. | Keep the board totals visible during review. |

In linked mode the board acts as a second input surface for one operator.
It must never increment speculatively and then increment again on receipt of
a snapshot. A reset gesture cannot silently clear a live match. Proposed
behavior is to request confirmation on Remote14 in Local mode and disable
raw reset in Dash14 mode. Use the normal set actions there.

## Pairing and session selection

Score14 is the BLE peripheral and GATT server. Remote14 or the standalone
iOS app is the central and client. Keep one selected coordinator. Remember
multiple bonds and require an explicit switch before another client can
take over. A new connection alone carries no scoring authority.

- An intentional OFF → ON transition opens the existing short pairing window
  (about one minute). Boot with the switch on and link loss never open it.
- Show a six-digit passkey on the board for entry on the remote or phone.
  Require authenticated encrypted BLE before control writes. Reconnect to
  the known coordinator without opening discovery to new pairings.
- The blue LED blinks during pairing, stays lit for an active coordinator
  and is off otherwise. Signal stale score data separately.
- Negotiate protocol version and capabilities before enabling buttons.
  A snapshot-only phone session may continue to use its original behavior.
  Never send linked input to a client that cannot acknowledge it.

## Proposed GATT contract

| Characteristic | Operation from the central's perspective | Meaning |
| --- | --- | --- |
| DeviceInfo | Read | Firmware, protocol version and supported features |
| Session | Write and receive indications | Select or resume one coordinator session |
| ScoreState | Write | Full snapshot, session ID and increasing local revision |
| ButtonEvent | Receive indications | Session ID, sequence and logical button action |
| EventAck | Write | Application result for a specific sequence |
| Status | Read or subscribe | Link, stale state and manual changes |

Version the binary format. Agree on UUIDs, encoding, outstanding event limits,
retry cadence, reboot identity and rollover before committing schemas. Use
shared fixtures under `protocol/` once both endpoints need them. Keep BLE
identities independent of Dash14 tokens and server revisions.

## Delivery rules

```mermaid
sequenceDiagram
    participant B as Score14
    participant R as Remote14
    B->>R: Away +1, session A, sequence 73
    R->>R: Accept once and update local score
    R--xB: Application acknowledgement lost
    B->>R: Retry A, 73
    R->>B: Same acknowledgement
    R->>B: Snapshot A, revision 156, score 17–15
```

- **Remote press.** The central updates its score and writes a full snapshot.
  Applying a snapshot never emits a button event. Ignore older revisions and
  foreign sessions. Repeating the current snapshot has no effect.
- **Board press.** Retain the event until the central reports acceptance or
  rejection. A BLE transport acknowledgement alone cannot prove application
  acceptance. Retry with the same session and sequence. A duplicate receives
  the same result. Two actual presses have distinct identities.
- **Server delay.** In Dash14 mode Remote14 journals the event before local
  acceptance and independently submits it over HTTPS. In Local mode only the
  counter changes. Neither flow waits for the Internet to refresh the board.
- **Disconnect during a press.** Resume unresolved delivery only within the
  same validated session. If the result cannot be established, flag it for
  review. Never reissue an uncertain press as a new event after reboot.

## Reconnection and acceptance tests

On a clean reconnect to the same coordinator, request a current snapshot.
After explicit manual edits, report the local totals before accepting any
replacement. Offer the coordinator score, an explicit authorized correction
to match the board, or cancellation. A total alone cannot identify the
rallies that occurred. Never upload manual changes automatically.

Test Home/Away with swapped display sides, simultaneous distinct inputs,
duplicate events, lost acknowledgements, delayed snapshots, coordinator
replacement, reboot and a disconnect during reset. Confirm that a second
bonded client cannot write. Repeat the manual prototype tests with the radio
off. Exercise both modes with no Internet and measure press-to-display p95
while Remote14 scans Wi-Fi. A healthy-link target below 100 ms is proposed.
No hardware result is claimed here.

See [Remote14 recovery](https://github.com/smith3v/remote14/blob/main/docs/synchronization.md)
for queue replay and server handover.
