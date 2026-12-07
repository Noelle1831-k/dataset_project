# Layout Designer — symbolic layout engine

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every mutating command pushes a full snapshot of the previous state onto an undo
stack (depth 64, oldest entry dropped when full). Invalid input always prints a
single `ERR <CODE>` line and never aborts the process.

## State
- `grid`   : snapping cell, integer `0..4096` (default 0 = disabled)
- `shapes` : at most 512 boxes, each `(id, x, y, w, h, layer)`
- `undo`   : snapshot stack

`id` is 1..16 chars, first char alphanumeric, remaining alphanumeric or `_ - .`
Coordinates `x,y` are `0..100000`; sizes `w,h` are `1..100000`; `layer` is `0..9`.

## Commands
| command | syntax | success output |
| --- | --- | --- |
| GRID | `GRID <cell>` | `OK GRID <cell>` |
| DEFINE | `DEFINE <id> <x> <y> <w> <h> <layer>` | `OK DEFINE <id>` |
| MOVE | `MOVE <id> <x> <y>` | `OK MOVE <id>` |
| RESIZE | `RESIZE <id> <w> <h>` | `OK RESIZE <id>` |
| ALIGN | `ALIGN <X\|Y> <ref> <id>...` | `OK ALIGN <count>` |
| SELECT | `SELECT <x> <y> <w> <h>` | `SEL <count> <id,id,...>` |
| STATS | `STATS` | `STAT n=.. area=.. mean=.. max=.. min=.. overlaps=.. layers=..` |
| TOP | `TOP <k>` | `TOP <m> <id:area,...>` |
| EXPORT | `EXPORT` | `EXPORT <n>` then `SHAPE <id> <x> <y> <w> <h> <layer>` |
| UNDO | `UNDO` | `OK UNDO <NAME>` |

`ALIGN` is atomic: every referenced id must exist, otherwise nothing changes.
`SELECT` keeps only shapes fully contained in the region, ids ascending.
`TOP` ranks by area descending, then layer ascending, then id ascending.
`STATS` mean is floor division of the total area by the shape count; `max`/`min`
break area ties by smallest id; `overlaps` counts strictly positive-area pairwise
intersections; `layers` prints ten comma separated per-layer counts.

## Errors
`ERR UNKNOWN`, `ERR ARG`, `ERR RANGE`, `ERR DUPLICATE`, `ERR NOT_FOUND`,
`ERR EMPTY`, `ERR LIMIT`. All integer parsing is exact and sign explicit, so the
four language implementations agree byte for byte.
