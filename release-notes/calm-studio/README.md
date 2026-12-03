# Accessible Dial — Calm Studio / White Studio Concept Interface

Integrated release candidate: rotary-only adaptive multimodal IoT interface and companion firmware-core-driven browser lab. This is an AI-assisted development snapshot, not a validated production device.

- [Firmware and source](../../firmware/calm-studio/CALM_README_FIRST.md)
- [Firmware project](../../firmware/calm-studio/AccessibleDial/README.md)
- [Calm validation](../../firmware/calm-studio/AccessibleDial/calm_validation/README.md)
- [Haptic review (host model)](../../firmware/calm-studio/AccessibleDial_Haptic_Review/README.md)
- [Web project](../../web/white-studio-minimal/README.md)
- [Host results on this publication copy](PUBLIC_HOST_RESULTS.txt)
- [Web core results](WEB_CORE_RESULTS.txt)
- [Live virtual lab](https://accessible-dial-white.netlify.app/) (deployment status not verified by this archive).

## Scope and provenance
Firmware source: AccessibleDial_Master_Calm_Studio.zip (1,045 original files). The public copy includes all 154 files of the active AccessibleDial tree, haptic review source (without compiled host binaries), context/hardening test dependencies, selected version entry notes and the host script. Two config.h files substitute the TEST-NET-1 documentation address 192.0.2.1 for the original private broker address. Credentials remain blank. All other included firmware files match the original archive byte-for-byte. The complete original master is retained separately; historical duplicate trees, internal audit logs, raw archive files and generated host binaries are not public. The haptic review is not a verified motor driver implementation.

Web source: AccessibleDial_White_Studio_Minimal.zip plus Studio Groove media gallery update. The Concept Interface changes the browser C++ bridge, WASM and HTML; original firmware headers, gallery PNG and both MP4s remain unchanged. Includes original gallery PNG, source, WASM, HTML, tests, build script and integrity manifest. The gallery image matches the user-supplied PNG exactly.

## Verification status
Host regression and Node WASM tests rerun on the public copy. Earlier reports are retained; see web tests/CONCEPT_RESULTS.txt for the new browser-only interface validation. Target ESP32 compile, hardware timing, real sensor/MQTT/actuator behaviour and Netlify deployment are not verified. No actual device is controlled by the browser. Publication requires team authorization and permission to share the included material. Do not expose a broker or use the lab as proof of physical safety.

## Build/test
Host: `cd firmware/calm-studio/AccessibleDial && bash calm_validation/run_checks.sh`.
Web: `cd web/white-studio-minimal && node tests/test_core.cjs`.
See each source README for dependencies and limitations. Deploy only the web `site/` directory.

## Concept Interface update
Separate Stopwatch and Timer tabs, direct grouped control navigation, and eight live virtual concept states. The original physical rotary-only firmware is preserved.

## Hardware features candidate
See [feature integration](../../firmware/calm-studio/AccessibleDial/feature_validation/README.md) for new paired profiles, test results and limitations. Hardware target and motor drive not qualified. The web remains a virtual laboratory.

## Rotary interface restored
The web now uses the Sender feature-profile rotary menu header for its actual input path (13 pages / 75 labels). Activity follows Light; Stopwatch and Timer are also optional independent web shortcuts sharing the same session. Browse, dwell to enter, rotate to select, dwell to apply. No physical firmware files or original gallery/media files changed from the Hardware Features Candidate. New browser and WASM tests passed; no target compilation, real hardware test or live deployment was performed. See [rotary browser regression](../../web/white-studio-minimal/tests/ROTARY_BROWSER_RESULTS.txt).
