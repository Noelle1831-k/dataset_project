# Photo Background Eraser — symbolic alpha-mask engine

Pure `stdin` -> `stdout` line protocol. One command per line. Blank lines and lines
whose first non-space character is `#` are ignored. `QUIT` (or EOF) terminates with
exit code 0. Every invalid input prints exactly one `ERR <CODE>` line and keeps the
program alive.

## Canvas model

A canvas is a `w` by `h` grid of alpha-mask cells, `x` in `[0, w)`, `y` in `[0, h)`,
row-major. Cell values are integers: `1` = retained foreground, `0` = erased
background. `INIT` fills every cell with `1` (nothing erased yet).

Hard limits: `1 <= w <= 64`, `1 <= h <= 64`, `w * h <= 4096`. History depth is
capped at 128 entries (oldest entries are dropped). `QUERY RANK` accepts
`1 <= k <= 64`.

## Commands

| Command | Meaning | Success output |
|---|---|---|
| `INIT <w> <h>` | Discard the current canvas, create a fresh all-foreground canvas, clear nothing else (history keeps growing). | `OK INIT <w> <h>` |
| `SET <x> <y> <v>` | Write a single alpha cell, `v` in `{0, 1}`. | `OK SET` |
| `RECT <x1> <y1> <x2> <y2> <v>` | Inclusive rectangle fill, requires `x1 <= x2` and `y1 <= y2`. | `OK RECT <changed>` |
| `FLOOD <x> <y> <v>` | 4-connected flood fill of the region whose cells equal `mask[y][x]`. | `OK FLOOD <changed>` |
| `CROP <x1> <y1> <x2> <y2>` | Replace the canvas with the inclusive sub-rectangle; coordinates restart at 0. | `OK CROP <w> <h>` |
| `UNDO` | Restore the state captured before the most recent mutating command. | `OK UNDO` |
| `QUERY <kind> [arg]` | Read-only analytics, see below. | see below |

`changed` counts cells whose stored value actually differs after the operation
(0 is legal). Mutating commands (`INIT`, `SET`, `RECT`, `FLOOD`, `CROP`) always
record one undo snapshot, even when `changed` is 0.

Every one of `INIT`, `SET`, `RECT`, `FLOOD`, `CROP` snapshots the *previous*
state. `UNDO` of an `INIT` therefore restores the canvas that existed before that
`INIT`, including the "no canvas yet" state.

## Query kinds

| Query | Output |
|---|---|
| `QUERY STATS` | `STATS <fg> <bg> <total> <coverage_bp> <mean_row_milli> <median_row>` |
| `QUERY BBOX` | `BBOX <minx> <miny> <maxx> <maxy>` or `BBOX NONE` when no foreground exists |
| `QUERY HIST` | `HIST <h> <c0> <c1> ... <c(h-1)>` foreground count of every row |
| `QUERY RANK <k>` | `RANK <n> [<area>:<minx>,<miny> ...]` up to `k` foreground components |

Derived numbers, all exact integer arithmetic on non-negative values:

* `coverage_bp = floor(fg * 10000 / total)`
* `mean_row_milli = floor(fg * 1000 / h)`
* `median_row` = integer median of the `h` per-row foreground counts (odd count:
  middle element; even count: `floor((a + b) / 2)` of the two middle elements)
* components are 4-connected regions of value `1`, ranked by `area` descending,
  then `miny` ascending, then `minx` ascending; `miny`/`minx` are the component's
  topmost row and leftmost column inside that row-family, reported as the
  smallest `y` in the component and the smallest `x` among cells on that row.

## Error codes

| Code | Trigger |
|---|---|
| `ERR UNKNOWN_CMD` | First token is not a known command (matched case-insensitively) |
| `ERR BAD_ARGS` | Wrong token count, or an argument that is not a strict signed decimal integer, or a malformed `QUERY` argument list |
| `ERR NO_CANVAS` | `SET`/`RECT`/`FLOOD`/`CROP`/`QUERY` before any successful `INIT`, or after an `UNDO` that removed it |
| `ERR RANGE` | Dimension, cell value, coordinate or rank bound violated |
| `ERR BAD_QUERY` | `QUERY` kind is not one of `STATS`, `BBOX`, `HIST`, `RANK` |
| `ERR EMPTY_HISTORY` | `UNDO` with no recorded snapshot |

Validation order per line: unknown command, then arity, then integer syntax, then
canvas presence, then value/coordinate bounds. `QUERY` validates kind before its
own arity so `QUERY WAT 3` reports `ERR BAD_QUERY`.

Integers must match `[+-]?[0-9]+` and are rejected beyond 1e9 magnitude.
