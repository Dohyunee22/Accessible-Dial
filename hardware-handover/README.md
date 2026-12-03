# Accessible Dial — White & Blocks / Final Gallery

Hardware integration candidate, December 2026. 16 LCD pages, 89 menu labels, 15 logical matrix patterns. White at boot; persistent timer and stopwatch; rotary-only Blocks mini-game. Browser shortcuts and left/right buttons operate the same virtual controller; the gallery retains the original board and two Studio Groove films. Firmware remains byte-identical to the previous White & Blocks candidate.

- [Hardware scope](docs/HARDWARE_AND_SCOPE_KR.md)
- [Rotary manual](docs/ROTARY_MANUAL_KR.md)
- [Host validation](validation/WHITE_BLOCKS_FULL_HOST_RESULTS.txt)
- [Web core validation](validation/WHITE_BLOCKS_WEB_CORE_RESULTS.txt)
- [Browser validation](validation/WHITE_BLOCKS_WEB_BROWSER_RESULTS.txt)
- [Web application](web/white-studio-minimal/)
- [Independent final verification](validation/FINAL_INDEPENDENT_VERIFICATION.txt)

Host and browser tests only. ESP32 target builds, physical measurements and active haptics remain pending. The browser is an offline virtual simulation. Public package excludes internal reports and archived originals.

## Source-first SIL revision

The firmware is retained unchanged. The web build now generates ignored HTML and WASM from source. `SHA256SUMS.txt` and web `SHA256SUMS` describe the earlier distributed archive and its original generated files; use the new CI artifacts for the current static build.
