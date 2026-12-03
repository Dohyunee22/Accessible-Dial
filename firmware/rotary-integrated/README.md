# Accessible Dial — Rotary-only integration candidate

Review snapshot, 2026-12-03. This folder contains active Sender/Receiver firmware, shared state-machine code, host regression tests and technical documentation. The original Bauhaus renderer and matrix patterns are retained.

- [Integration design and limitations](AccessibleDial/rotary_validation/README.md)
- [Host validation](AccessibleDial/rotary_validation/HOST_RESULTS.txt)
- [Preservation report (full Master archive)](AccessibleDial/rotary_validation/PRESERVATION_RESULTS.txt)
- [Target build status](AccessibleDial/rotary_validation/TARGET_BUILD_STATUS.txt)
- [Physical acceptance plan](AccessibleDial/rotary_validation/BENCH_ACCEPTANCE.md)

This public-review copy omits historical archives, original-active backups, the full original manifest and private project artifacts. Local broker addresses are replaced with loopback placeholders; original hardware configuration in the private Master is unchanged. Network integration is not ready out of the box. No credentials are included. Legacy dashboard files are retained solely for regression; integrated profiles do not use them as control interfaces. Original Master results are historical, not proof of current target builds.

Target firmware build, physical display/matrix/sensor validation, and motor/haptic validation remain pending. No motor control was added. Do not treat this as a deployment-ready release.

AI-assisted integration; preserve existing team attribution and review permissions before publishing.
