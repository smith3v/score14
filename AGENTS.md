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
## Development practices

- Keep it simple (KISS). Solve the current requirement with the smallest
  clear design. Prefer straightforward code over abstractions for future
  features, and keep hardware-independent logic testable on a Mac.
- Use idiomatic C++ supported by the configured toolchain. Prefer explicit
  ownership, RAII where resources need managing, const-correct interfaces,
  and standard-library types over custom machinery. Avoid unnecessary
  dynamic allocation in firmware hot paths.
- Keep dependencies minimal and explicit. Declare and pin required tool
  and library versions in the project configuration. Use project-local
  tooling and caches where practical, such as a Python `.venv` and an
  isolated PlatformIO core directory. Do not require global pip installs
  or commit downloaded dependencies, local environments, or build output.
- Keep the firmware tests runnable locally without GitHub Actions or a
  connected board. Document prerequisites, setup, and repeatable commands in
  the relevant README. CI may run those same commands later.

- Prefer small, focused commits. Do not report a green build or successful
  hardware test unless it was actually run.
