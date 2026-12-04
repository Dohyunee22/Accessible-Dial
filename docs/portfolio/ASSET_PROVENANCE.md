# Asset sources

| Asset | Origin |
|---|---|
| [White Studio banner](media/white-studio-banner.svg) | Exported from the web `brand-icon` geometry; standalone text layout. |
| [Interface mark](media/adaptive-multimodal-identity.svg) | Exported from the web `footer-mark` SVG. |
| [Concept board](../../hardware-handover/web/white-studio-minimal/site/assets/original-ui-board.png) | Original 1672 × 941 PNG, unchanged. |
| [Landscape MP4](../../hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-16x9.mp4) | Original release film; thumbnail extracted from video. |
| [Portrait MP4](../../hardware-handover/web/white-studio-minimal/site/assets/media/studio-groove-9x16.mp4) | Original release film; thumbnail extracted from video. |

The SVGs are source-derived exports, not independently supplied standalone logos. The board and films are concept/brand material. Source: [web template](../../hardware-handover/web/white-studio-minimal/source/index.template.html).

## SIL screenshots

[Light](media/sil-light-preview.png), [Timer](media/sil-timer-preview.png) and [Blocks](media/sil-blocks-preview.png) were captured from the existing web template and rebuilt WebAssembly in Chromium. For offline capture, the WASM was supplied as a data URI. Production HTML loads the separate WASM file over HTTP. The interface was exercised using its existing controls. The Light image is cropped to the control panel; Timer and Blocks show the rotary LCD. These images do not verify the live Netlify deployment or physical hardware.

WASM SHA-256: `01f043d7bb370dda6bbd9d43fd98eccd8a72cd8de079f709e501f680e67e8dc7`.
