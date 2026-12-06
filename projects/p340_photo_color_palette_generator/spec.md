# p340_photo_color_palette_generator

Deterministic, integer-only photo palette engine. Reads commands from stdin,
one per line, writes results to stdout. Blank lines are ignored. `QUIT` or EOF
terminates with exit code 0. Every malformed request prints `ERR <CODE>` and
execution continues.

## Canvas model

An image is a `w * h` grid of cells. Cells start *unset* (sentinel `-1`).
Only set cells take part in palettes and statistics. Colors are stored as a
packed integer `r * 65536 + g * 256 + b` and printed as `#RRGGBB` (uppercase).

## Commands

| # | Command | Meaning |
|---|---------|---------|
| 1 | `IMG <id> <w> <h>` | create an empty canvas, `1 <= w,h <= 256`, `w*h <= 65536`, id unique |
| 2 | `SET <id> <x0> <y0> <x1> <y1> <RRGGBB>` | paint the inclusive rectangle with one color |
| 3 | `SHADE <id> <x0> <y0> <x1> <y1> <pct>` | multiply every channel of set cells by `pct/100` using floor division and saturating each channel at 255, `0 <= pct <= 200` |
| 4 | `PALETTE <id> <k>` | dominant palette, top `k` (`1..32`) 4-bit bins |
| 5 | `COMP <id> <k>` | same ranking, channels inverted (`255 - c`) |
| 6 | `STATS <id>` | aggregate report over set cells |
| 7 | `UNDO` | revert the most recent `IMG`, `SET` or `SHADE` |

## Outputs

```
OK IMG <id> <w> <h>
OK SET <id> <painted>
OK SHADE <id> <shaded>
PALETTE <id> <n>
#RRGGBB <count>          (n lines, count desc then bin id asc)
COMP <id> <n>
#RRGGBB <count>          (n lines, source ordering and source count)
STATS <id> <filled> <distinct> <meanR> <meanG> <meanB> <minLum> <maxLum> <bins>
OK UNDO SET <restored>
OK UNDO SHADE <restored>
OK UNDO IMG <id>
ERR SYNTAX | ERR ARG | ERR ID | ERR RANGE | ERR DUP | ERR EMPTY
```

An image with zero set cells reports `PALETTE <id> 0` / `COMP <id> 0` (header
only) and `STATS <id> 0 0 0 0 0 -1 -1 0`.

## Palette quantization

Each set color falls into a 4-bit-per-channel bin:
`bin = (r >> 4) * 256 + (g >> 4) * 16 + (b >> 4)` giving 4096 bins.
A bin's representative color is the floor integer mean of its members
(`sumR/count`, `sumG/count`, `sumB/count`). Ranking is by member count
descending, then bin id ascending. `k` caps the reported entries.

## Statistics

`filled` = set cells, `distinct` = distinct packed colors, `mean*` = floor
channel means, `minLum`/`maxLum` = min/max of `(299*r + 587*g + 114*b)/1000`
with floor division, `bins` = number of occupied 4-bit bins.

## Errors

* `ERR SYNTAX` unknown verb or wrong arity
* `ERR ARG` non-numeric integer, bad hex, out-of-range scalar (`k`, `pct`)
* `ERR ID` unknown image id
* `ERR RANGE` coordinates outside `[0,w) x [0,h)` or inverted rectangle
* `ERR DUP` image id already registered
* `ERR EMPTY` undo with an empty history

History keeps at most 128 mutations, dropping the oldest entries first.
