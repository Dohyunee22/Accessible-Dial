# Engineering Decisions

## 1. Requested and Confirmed State Separation

Problem:
A requested value does not necessarily represent
an applied output.

Decision:
Maintain distinct requested and reported states.

Benefit:
Clearer behavior during delays, disconnections
and pending requests.

## 2. Shared C++ Logic

Problem:
Independent browser implementations can diverge
from firmware behavior.

Decision:
Compile selected original C++ algorithms
into WebAssembly.

Benefit:
Reduced duplication of core software behavior.

Trade-off:
Requires a separate browser compatibility layer
and WebAssembly build process.

## 3. Dual LCD Presentation

Problem:
Enlarging a native 240 x 240 framebuffer produces
visible pixelation.

Decision:
Retain Hardware View and add Studio View driven
by C++ view metadata.

Benefit:
Preserves the native rendering path while allowing
resolution-independent browser presentation.

Trade-off:
Studio View is visually adapted and is not
pixel-identical to the physical LCD.

## 4. Fault and Freshness Handling

Problem:
Delayed or stale information may misrepresent
the current system state.

Decision:
Use explicit state and freshness handling.

Benefit:
More predictable diagnostic behavior.

## 5. Experimental Policy Isolation

Problem:
Unintegrated features may compromise the
interpretation of active system capabilities.

Decision:
Keep the context-aware policy explicitly separate.

Benefit:
Clearer verification boundaries.

## 6. Software and Hardware Validation Separation

Decision:
Report compilation, software checks and physical
measurements as distinct evidence categories.

Reason:
Passing software tests does not establish
physical system reliability.
