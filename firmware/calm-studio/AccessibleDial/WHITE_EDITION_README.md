
# Accessible Dial - White Edition

## Architecture

The original control and communication algorithms remain
separate from the LCD presentation layer.

The LCD consumes copied snapshots through FreeRTOS queues.
UI commands do not apply brightness settings.

The sender remains motor-free.

## Interface

- Bauhaus boot identity
- White, Dark and high-contrast themes
- Geometric brightness gauge
- Thirteen information pages
- Fault and pending-state priority
- Partial redraw
- Session ambient history
- Observed brightness analytics
- Explicit settings storage
- Three view-only favorites
- Auto-home and optional display blanking

## Commands

ui next
ui prev
ui home
ui white
ui dark
ui contrast
ui large
ui auto
ui idle
ui wake
ui save
ui reset
ui clearstats

ui capture 1
ui capture 2
ui capture 3

ui fav 1
ui fav 2
ui fav 3

ui page light
ui page environment
ui page trend
ui page control
ui page suggestion
ui page network
ui page sensor
ui page accessibility
ui page favorites
ui page activity
ui page performance
ui page system
ui page guide

## Data integrity

ADC readings are relative counts, not calibrated lux.

The existing ambient feature enable flags are unchanged.

Usage counters are observed confirmed value changes,
not command success counts.

Observed UI settle duration is not MQTT RTT.

Simulation data must not be interpreted as physical output.

Settings are saved only on explicit request.

Display blanking does not guarantee lower backlight power.

Favorites are stored and viewed without applying brightness.

## Validation

Host tests cover the UI core.

The final ESP32 builds verify compilation but not LCD
pixel output, execution timing or physical performance.

Boot rendering and other display behavior require
physical verification by the responsible lab supervisor.

No firmware upload is performed by the generator.

No physical haptic implementation is added.

No commercial certification or zero-defect claim is made.

Before sharing the ZIP, review configuration files
for private network credentials.
