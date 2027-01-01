# Built-in printer profiles

All figures are the manufacturers' published build volumes (X × Y × Z, millimetres), compiled from public
specification pages. The menu shows **only build volumes**: they are grouped by vendor and deduplicated
within each vendor, so models with the same volume share one entry and model names are never listed.
Nominal figures can differ from the usable volume in a slicer; use **Custom** for any other volume.

| Vendor | Build volume (mm) |
|---|---:|
| Creality | 300 × 300 × 300 |
| Creality | 220 × 220 × 250 |
| Creality | 350 × 350 × 350 |
| Creality | 220 × 220 × 240 |
| Creality | 300 × 300 × 330 |
| Creality | 220 × 220 × 280 |
| Bambu Lab | 350 × 320 × 325 |
| Bambu Lab | 340 × 320 × 340 |
| Bambu Lab | 330 × 320 × 325 |
| Bambu Lab | 256 × 256 × 260 |
| Bambu Lab | 256 × 256 × 256 |
| Bambu Lab | 180 × 180 × 180 |
| Prusa | 250 × 210 × 220 |
| Prusa | 250 × 220 × 270 |
| Prusa | 180 × 180 × 180 |
| Prusa | 360 × 360 × 360 |
| Elegoo | 225 × 225 × 265 |
| Elegoo | 320 × 320 × 385 |
| Elegoo | 420 × 420 × 480 |
| Elegoo | 256 × 256 × 256 |
| Anycubic | 250 × 250 × 260 |
| Anycubic | 250 × 220 × 220 |
| Anycubic | 420 × 420 × 500 |
| QIDI | 325 × 325 × 315 |
| QIDI | 280 × 280 × 270 |
| QIDI | 245 × 245 × 240 |
| Voron | 250 × 250 × 250 |
| Voron | 300 × 300 × 300 |
| Voron | 350 × 350 × 350 |
| Custom | 10–5000 each axis |

## Public sources used

- Creality: K1 / K1C / K1 SE specification comparison
  (<https://store.creality.com/mx/blogs/sugerencia/k1-k1-se-o-k1c-cual-debo-comprar?lang=en>), K2 Plus
  (<http://www.creality.cn/index.php/product-125.html>), Ender-3 V3 SE / KE
  (<https://store.creality.com/uk/blogs/tutorial/ender-3-v3-ke-3d-printer-new-arrival>), Ender-3 V3 Plus
  (<https://www.creality.com/ru/products/creality-ender-3-v3-plus>), Ender series parameter comparison
  (<https://store.creality.com/ca/blogs/all/ender-series-3d-printers-parameter-comparison>), K1 Max from
  Creality's product specifications.
- Bambu Lab: print volume notes for X1 / P1 / A1 / A1 mini
  (<https://wiki.bambulab.com/en/knowledge-sharing/print-volume-limitations>), A2L
  (<https://blog.bambulab.com/bambu-lab-a2l-creative-playground-extra-large/>), X2D main nozzle
  (256 × 256 × 260 mm), H2S (340 × 320 × 340 mm), H2C/H3C (330 × 320 × 325 mm) and P3C
  (256 × 256 × 260 mm) from Bambu Lab specifications. Covered models, grouped by unique volume:
  A1 mini; A1 / P1P / P1S / P2S / X1 / X1 Carbon / X1E; P3C / X2D; A2L / H2C / H3C; H2S; H2D / H2D Pro.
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
