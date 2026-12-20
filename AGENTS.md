# Score14 repository guide

- Use English for project documentation, diagrams, commit messages,
  issues, pull requests, and GitHub review comments.

- Read [the implementation plan](docs/plan.md) before changing scope.
  Keep the first milestone fully usable without iOS, BLE, Wi-Fi, Dash14,
  or Stream14. Do not couple the firmware's scoring logic to I/O.
- Keep the BOM in [hardware/bom.md](hardware/bom.md), wiring in
  [hardware/wiring/](hardware/wiring/README.md), and enclosure models in
  [hardware/enclosure/](hardware/enclosure/README.md).
  Update the wiring table and diagram together if pin assignments change.
- Do not commit binary files. For enclosure models, commit only the
  editable OpenSCAD (`.scad`) sources. Generate preview and print files
  such as USDZ, STL, and 3MF locally and keep them out of Git.
- Separate a design proposal, a datasheet limit, and a bench measurement.
  Record hardware revision, test setup, power source, and measurements
  before marking hardware changes verified. Never power a matrix from
  the Mac's programming connection. Do not commit credentials, private
  match data, personal screenshots, or local build output.
- Put ESP32 code and host tests under [firmware/](firmware/README.md).
  Test startup at zero, independent scores, lower bound, debounce and
  guarded reset. Test the display, buttons and power separately on hardware.
- Put the Xcode project and its tests under [ios/](ios/README.md).
  When adding BLE, update the protocol documentation and both endpoints
  together. Test stale or duplicate snapshots, reconnection, and the
  one-active-scorer rule. Record what was not verified on real devices.

- Prefer small, focused commits. Do not report a green build or successful
  hardware test unless it was actually run.

## Development practices

- KISS: use the simplest design that meets the current requirements.
- Use idiomatic C++: prefer value types, explicit ownership, RAII, and
  standard-library types supported by the configured toolchain.
- Reuse the framebuffer without per-frame allocations. Keep input
  responsive during animation. Pass time explicitly; do not sleep in tests.
- Pin dependencies and isolate tooling per project (e.g. Python `.venv`
  and a local PlatformIO core directory). Keep these out of Git.
- Keep firmware tests runnable locally without CI or hardware. Document
  reproducible setup and commands in the relevant README.
