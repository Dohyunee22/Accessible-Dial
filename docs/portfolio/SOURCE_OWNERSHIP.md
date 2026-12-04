# Source layout

Use [`hardware-handover/`](../../hardware-handover/) for the current firmware candidate. Its [`web/white-studio-minimal/`](../../hardware-handover/web/white-studio-minimal/) directory is the maintained browser simulator. The root `firmware/` and `web/` trees are earlier snapshots.

The [header map](../../hardware-handover/web/white-studio-minimal/source/shared_headers.json) maps 15 shared headers to Sender and Receiver sources. `build.sh` copies them into a temporary include directory. Only `context_services.h` and `sonic_wire.h` are kept as web-specific headers.

The [angle replay tool](../../tools/angle-input-porting/README.md) also builds against the maintained sources. Neither tool stores its generated WASM in Git. The original design assets remain versioned.

The [SIL workflow](../../.github/workflows/portfolio-web-regression.yml) produces the release ZIP and checksum. [v1.0.0](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.0.0) and [v1.1.0](https://github.com/Dohyunee22/Adaptive-Interface-Engineering/releases/tag/sil-v1.1.0) are retained as fixed versions. Historical copies and their test records remain in place where referenced.


## Generated artifacts

The source templates load the compiled WASM and original media as separate resources. Generated HTML, WASM and replay build products are ignored. Original media remain versioned as source assets. Run `python3 tools/audit_source_tree.py` at the repository root to verify the tracked paths and report file-extension byte totals; these are not GitHub Linguist percentages.
