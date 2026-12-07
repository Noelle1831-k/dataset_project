# Photo Background Remover — Symbolic CLI Contract

Pure stdin -> stdout line protocol. Blank lines are ignored. `EXIT`, `QUIT`, or EOF
terminates the process with exit code 0. Invalid input never crashes: it emits
`ERR <CODE>` and the session continues.

## State model

Each photo is a `w x h` raster (`1 <= w,h <= 32`) with one integer color per pixel
(`0..255`, or `-1` meaning transparent) and one mask bit per pixel
(`1` subject / `0` background). Photos are keyed by an identifier of 1..24 chars
from `[A-Za-z0-9_-]`. Every accepted mutation increments the photo version and
pushes a state snapshot into a bounded journal (most recent 8 states retained).

## Commands

| Command | Grammar |
| --- | --- |
| `LOAD` | `LOAD <id> <w> <h> <bg>` — create a photo filled with `bg`, mask all 0 |
| `PAINT` | `PAINT <id> <x> <y> <c>` — set pixel color |
| `MASK` | `MASK <id> <x> <y> <v>` — set mask bit (`v` in `{0,1}`) |
| `APPLY` | `APPLY <id> CUTOUT` — mask-0 pixels become transparent |
| | `APPLY <id> REFINE <r>` — erode subject by Chebyshev radius `r` (`1..8`) |
| | `APPLY <id> REPLACE <c>` — paint every mask-0 pixel with `c` |
| `INSPECT` | `INSPECT <id>` — raster statistics |
| `FILTER` | `FILTER <key> <op> <value>` — `key` in `coverage,subject,removed,w,h`, `op` in `<,<=,>,>=,==` |
| `ROLLBACK` | `ROLLBACK <id> <steps>` — restore a journalled state (`steps >= 1`) |

## Outputs

```
OK LOAD <id> w=<w> h=<h> pixels=<w*h> bg=<bg>
OK PAINT <id> x=<x> y=<y> c=<c> version=<v>
OK MASK <id> x=<x> y=<y> v=<v> subject=<n> version=<v>
OK APPLY <id> mode=<MODE> changed=<n> version=<v>
ALERT EMPTY_SUBJECT <id>            (only when an APPLY leaves zero subject pixels)
OK ROLLBACK <id> steps=<n> version=<v> subject=<n>
OK INSPECT <id> w=<w> h=<h> subject=<n> coverage=<bp> removed=<n> mean=<m> p50=<a> p90=<b> bbox=<x0>,<y0>,<x1>,<y1>
OK INSPECT ... bbox=none             (when subject count is zero)
OK FILTER count=<n> ids=<a,b,c>      (ids sorted ascending; `ids=-` when empty)
```

`coverage` is integer basis points, `subject * 10000 // (w*h)`. `mean` is integer
floor average of subject colors. `p50`/`p90` are nearest-rank percentiles of
subject colors (sorted ascending, index `n*p//100` capped at `n-1`). `removed`
counts transparent pixels.

## Error codes

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR DUP_ID`, `ERR NO_PHOTO`, `ERR NO_HISTORY`,
`ERR BAD_MODE`, `ERR BAD_FILTER`. Exit code is always 0.
