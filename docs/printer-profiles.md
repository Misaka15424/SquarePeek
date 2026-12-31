# Built-in printer profiles

All figures are the manufacturers' published build volumes (X × Y × Z, millimetres), compiled from public
specification pages. Models from the same vendor with the same X/Y/Z volume share one menu entry.
Nominal figures can differ from the usable volume in a slicer; use **Custom** for any other machine or volume.

| Vendor | Menu option (merged by build volume) | Build volume (mm) |
|---|---|---:|
| Creality | K1 Max | 300 × 300 × 300 |
| Creality | K1 / K1C / K1 SE / Ender-3 V3 SE | 220 × 220 × 250 |
| Creality | K2 Plus | 350 × 350 × 350 |
| Creality | Ender-3 V3 KE | 220 × 220 × 240 |
| Creality | Ender-3 V3 Plus | 300 × 300 × 330 |
| Creality | Ender-5 S1 | 220 × 220 × 280 |
| Bambu Lab | H2D | 350 × 320 × 325 |
| Bambu Lab | X1 Carbon / P1S / P1P / A1 | 256 × 256 × 256 |
| Bambu Lab | A1 mini | 180 × 180 × 180 |
| Prusa | MK4 / MK4S | 250 × 210 × 220 |
| Prusa | CORE One | 250 × 220 × 270 |
| Prusa | MINI+ | 180 × 180 × 180 |
| Prusa | XL | 360 × 360 × 360 |
| Elegoo | Neptune 4 Pro | 225 × 225 × 265 |
| Elegoo | Neptune 4 Plus | 320 × 320 × 385 |
| Elegoo | Neptune 4 Max | 420 × 420 × 480 |
| Elegoo | Centauri Carbon | 256 × 256 × 256 |
| Anycubic | Kobra 3 | 250 × 250 × 260 |
| Anycubic | Kobra 2 Pro | 250 × 220 × 220 |
| Anycubic | Kobra 2 Max | 420 × 420 × 500 |
| QIDI | X-Max 3 | 325 × 325 × 315 |
| QIDI | X-Plus 3 | 280 × 280 × 270 |
| QIDI | Q1 Pro | 245 × 245 × 240 |
| Voron | 2.4 (250 mm) | 250 × 250 × 250 |
| Voron | 2.4 (300 mm) | 300 × 300 × 300 |
| Voron | 2.4 (350 mm) | 350 × 350 × 350 |
| Custom | any X / Y / Z | 10–5000 each |

## Public sources used

- Creality: K1 / K1C / K1 SE specification comparison
  (<https://store.creality.com/mx/blogs/sugerencia/k1-k1-se-o-k1c-cual-debo-comprar?lang=en>), K2 Plus
  (<http://www.creality.cn/index.php/product-125.html>), Ender-3 V3 SE / KE
  (<https://store.creality.com/uk/blogs/tutorial/ender-3-v3-ke-3d-printer-new-arrival>), Ender-3 V3 Plus
  (<https://www.creality.com/ru/products/creality-ender-3-v3-plus>), Ender series parameter comparison
  (<https://store.creality.com/ca/blogs/all/ender-series-3d-printers-parameter-comparison>), K1 Max from
  Creality's product specifications.
- Bambu Lab: print volume notes for X1 / P1 / A1 / A1 mini
  (<https://wiki.bambulab.com/en/knowledge-sharing/print-volume-limitations>); H2D from Bambu Lab
  specifications (350 × 320 × 325 mm).
- Prusa: official FAQ
  (<https://help.prusa3d.com/fr/article/faq-foire-aux-questions_1932>); MINI+ and XL volumes from Prusa's
  published specifications.
- Elegoo: Neptune 4 Pro product page
  (<https://global.elegoo.com/products/elegoo-neptune-4-pro-fdm-3d-printer>), Neptune 4 Plus
  (<https://eu.elegoo.com/es-es/products/neptune-4-plus-fdm-3d-printer>), Centauri Carbon
  (<https://eu.elegoo.com/en-be/products/centauri-carbon-all-in-one-family-combo>), Neptune 4 Max from
  Elegoo's published specifications.
- Anycubic: Kobra 2 Pro (<https://uk.anycubic.com/products/kobra-2-pro>), Kobra 2 Max
  (<https://fr.anycubic.com/products/kobra-2-max>), Kobra 3
  (<https://eu.anycubic.com/collections/black-friday-deals/products/kobra-3>).
- QIDI: product comparison (<https://ca.qidi3d.com/pages/product-comparison-1>); Q1 Pro from QIDI's
  published specifications (245 × 245 × 240 mm).
- Voron 2.4: standard configurations (250 / 300 / 350 mm cube).

The machine-readable list lives in [`src/printer.h`](../src/printer.h).
