# Source ownership and release boundary

The current integration candidate lives in [`hardware-handover/`](../../hardware-handover/). Its firmware tree is the maintained source for shared interaction and state modules. The SIL adapter is in [`web/white-studio-minimal`](../../hardware-handover/web/white-studio-minimal/) within that tree. The root-level legacy web and firmware paths are historical development snapshots; do not use them as the current integration target.

The [header map](../../hardware-handover/web/white-studio-minimal/source/shared_headers.json) resolves 15 common headers at build time. A temporary include directory maintains the original include layout. `context_services.h` and `sonic_wire.h` have web-specific differences and remain local. This revision does not modify the physical firmware. Historical baseline files and manifests are retained where needed for regression or historical reproducibility.

Generated HTML and WASM are ignored. Original design and film files remain versioned inputs. The [SIL workflow](../../.github/workflows/portfolio-web-regression.yml) compiles, tests and packages the canonical web application. Tagged releases publish verified packages and checksums. The published [sil-v1.0.0](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.0.0) remains a fixed baseline; new tested revisions use new tags.

A duplicate legacy web mirror is eligible for removal only when every tracked file has an identical canonical counterpart. If a divergence or an active reference exists, retain the mirror until that dependency is resolved. Git history and prior tags remain intact. Language statistics are a consequence of maintained source ownership, not a target metric.
