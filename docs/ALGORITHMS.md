# Algorithm Documentation

## 1. Rotary Input

Source: dial_logic.h

The rotary input model normalizes angular changes
across the circular boundary and accumulates angular
movement for discrete brightness adjustments.

Supported adjustment increments:

- Precision: 1 percentage point.
- Normal: 10 percentage points.
- Quick: 25 percentage points.

Output values remain within the logical range 0 to 100.

## 2. Display State Model

Source: white_ui_core.h

Responsibilities include snapshot validation,
session-aware state management, ambient freshness,
settings, history and observed activity statistics.

The model distinguishes Unavailable, Pending,
Confirmed and Simulation.

A confirmed state requires matching valid
requested and reported brightness values.

## 3. Ambient Sample Management

Source: white_ui_core.h, interface_state.h

The relative ADC range is 0 to 4095.

The software considers sample validity, identity,
ordering and freshness. Duplicate or conflicting
samples and expired data require explicit handling.

The LCD model uses a 2500 ms ambient freshness
limit and a bounded 24-sample history.

Recommendations require approval and are not
equivalent to autonomous physical control.

## 4. LCD Presentation

Source: white_ui_view.h, white_ui_render.h

The view layer determines:

- Display text.
- Icon type.
- Icon and status colors.
- Circular gauge visibility and value.
- Graph samples.
- Footer notices.

The original renderer targets a native
240 x 240 framebuffer.

## 5. Matrix Display

Source: matrix_frame.h, matrix_extended.h

The logical matrix consists of 9 columns and 8 rows.

The extended matrix model provides 15 display modes.
Logical extended-mode pixel intensity is bounded at 60.

This bound is a software representation,
not an electrical safety measurement.

## 6. Audio Patterns

Source: audio_feedback.h

The software produces logical note sequences
for numeric readback and state notifications.

Numeric readback uses Morse digit patterns,
not synthesized speech.

## 7. Settings Persistence

Source: white_ui_core.h

Settings are encoded using a 10-byte structure,
including a CRC16 integrity check.

The software validates supported values before
accepting stored settings.

## 8. Experimental Context Policy

Source: firmware/experimental/matrix_context.h

This independently evaluated policy considers
system state, activity and display context.

It is not part of the active firmware integration.

## 9. Browser View Metadata

Source: tools/web_engine.cpp

The browser-specific bridge exports the C++
view model to JavaScript.

The metadata includes theme, glyph, tone,
gauge, text-size preference, blank state
and bounded graph samples.

Studio View consumes this metadata rather
than inferring status from rendered pixel colors.
