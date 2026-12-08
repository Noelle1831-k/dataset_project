# Photo Mosaic Maker — symbolic grid engine (Model B)

Pure stdin -> stdout line protocol. Blank lines are ignored; `EXIT`/`QUIT`/EOF
terminate with status 0. Any invalid input prints `ERR <CODE>` and the loop
continues (exit code stays 0).

## Identifiers and numbers

* Identifiers (`tid`, `mid`): 1..16 chars of `[A-Za-z0-9_-]`.
* Integers: canonical non-negative decimal, no sign, at most 9 digits.
* Mosaic modes: `LUMA`, `RGB`, `MIX`.

## Commands

### `TILE <tid> <r> <g> <b> <stock>`

Registers (or restocks) a source tile. `r,g,b` are 0..255, `stock` 0..900000.
Reply: `OK TILE tid=<tid> r=<r> g=<g> b=<b> stock=<stock>`.

### `MOSAIC <mid> <cols> <rows> <mode>`

Creates a mosaic canvas; `cols,rows` are 1..64, `cols*rows <= 4096`, mode one of
the three tags. All cells start empty. Duplicate `mid` is `ERR EXISTS`.
Reply: `OK MOSAIC mid=<mid> cells=<n> mode=<MODE>`.

Each cell `i` has a deterministic target colour derived from the main image:

```
r = (i*37 + cols*11) % 256
g = (i*59 + rows*7)  % 256
b = (i*97 + (cols+rows)*13) % 256
```

### `PLACE <mid> <cell> <tid>`

Places a tile copy into cell `cell` (0-based). Overwriting an occupied cell
returns the previous tile copy to stock first. Requires `tid` stock > 0.
Reply: `OK PLACE mid=<mid> cell=<i> tid=<tid> stock_left=<n>`.

### `CLEAR <mid> <cell>`

Removes the tile from the cell and returns it to stock (no-op cell is
`ERR EMPTY`). Reply: `OK CLEAR mid=<mid> cell=<i>`.

### `FILTER <rmin> <gmin> <bmin> <rmax> <gmax> <bmax> [top]`

Colour-window search over registered tiles. Each bound is 0..255 and
`min <= max`; `top` defaults to 5 and is 1..50. Ranking is ascending distance
from the window centre `(min+max)/2` per channel (integer, floored), ties by
`tid` ascending. Reply header `OK FILTER count=<returned>` followed by
`TILE tid=<tid> dist=<d> stock=<n>` lines.

### `REPORT <mid>`

Computes fills and fit statistics. `coverage_bp = filled*10000//cells`,
`mean_delta`, `p50_delta`, `p90_delta` are floor integers over the RGB channel
sum `|dr|+|dg|+|db|` (0..765) of filled cells, and
`score = avg_fit * coverage_bp // 10000` where fit is mode dependent
(10000 = perfect). Reply:

```
REPORT mid=<mid> cells=<n> filled=<n> coverage_bp=<bp> mode=<MODE> mean_delta=<n> p50_delta=<n> p90_delta=<n> score=<n>
```

Median: sorted deltas, odd -> middle, even -> floor of the two middles.
`p90` index: `((n-1)*90)//100`.

### `ROLLBACK <mid> <k>`

Undoes up to `k` (1..1000) most recent cell mutations of that mosaic by replay,
restoring tile stock. Reply: `OK ROLLBACK mid=<mid> reverted=<n> filled=<n>`.
No history is `ERR EMPTY`.

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NO_TILE`, `ERR NO_MOSAIC`,
`ERR NO_CELL`, `ERR NO_STOCK`, `ERR EMPTY`, `ERR RANGE`.
