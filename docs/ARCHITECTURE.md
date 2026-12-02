# System Architecture

## Architectural Layers

| Layer | Responsibility |
|---|---|
| Input | Rotary angle and adjustment requests |
| Control | Discrete increment and boundary logic |
| Communication | Requested and reported state |
| View Model | LCD text, glyph, tone and gauge selection |
| Rendering | Hardware framebuffer and SVG presentation |
| Feedback | LED Matrix and logical audio patterns |
| Validation | Regression checks and fault scenarios |

## Requested vs. Reported State

The software distinguishes a requested brightness
from the last confirmed reported brightness.

A pending request is not presented as a confirmed
physical output.

## LCD Architecture

The display model separates state interpretation
from rendering.

WhiteUI::makeView() provides presentation metadata,
including glyph, tone, ring, gauge and graph information.

The hardware renderer produces RGB565 framebuffer
output. The browser metadata bridge supports a
separate scalable SVG representation.

## Environmental Data

The software validates relative ADC values and tracks
sample identity and freshness. The display history
is bounded to 24 samples.

Relative ADC is not a calibrated lux measurement.

## Experimental Context Policy

The experimental context policy selects logical
matrix modes based on simulated operating conditions.

It remains separate from active firmware integration.

## Source Organization

- Sender_v3/include: input and LCD-related modules.
- Receiver_v5/include: matrix and audio-related modules.
- experimental: independent context policy.
- tools/web_engine.cpp: browser-specific integration.

No real hardware is connected by the browser demo.
