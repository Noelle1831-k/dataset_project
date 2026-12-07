# DesignBoard — Deterministic Symbolic Canvas Engine

Pure `stdin` -> `stdout` line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
All arithmetic is exact integer arithmetic. Every invalid command prints `ERR <CODE>` and
execution continues with exit code 0.

## State
- Canvas: `W H` integers, `1..5000`.
- Element: `id`, `kind` (SHAPE|IMAGE|ICON|NOTE), `x`, `y`, `w`, `h`, `style` (0..9), `layer`.
- Connector: `src -> dst` single directed edge, unique per pair, max 1 per (src,dst).

## Commands

### `CANVAS <w> <h>`
Initialize/reset canvas. Fails `ERR BAD_ARG` if not two positive ints <= 5000.

### `ADD <id> <kind> <x> <y> <w> <h>`
Create element. `id` is `[a-z0-9_]{1,16}`, unique. `kind` in the 4 allowed kinds.
Requires `x>=0, y>=0, w>=1, h>=1, x+w<=W, y+h<=H`. Duplicate id -> `ERR DUP_ID`.
Unknown kind -> `ERR BAD_KIND`. Out of canvas -> `ERR OUT_OF_BOUNDS`.
Success prints `OK ADD <id> <layer>` where layer = current element count (0-based).

### `MOVE <id> <dx> <dy>`
Shift element. Fails `ERR NO_ID` if missing. Fails `ERR OUT_OF_BOUNDS` if new box
leaves canvas. On success prints `OK MOVE <id> <x> <y>`.

### `STYLE <id> <style>`
Set style 0..9. `ERR NO_ID`, `ERR BAD_ARG` (out of range / non-integer).

### `LINK <id1> <id2>`
Directed connector. `ERR NO_ID` for missing endpoints, `ERR SELF_LINK` if equal,
`ERR DUP_LINK` if the pair already exists. Prints `OK LINK <id1> <id2> <count>`
where count is total connectors after insertion.

### `DEL <id>`
Remove element plus incident connectors. `ERR NO_ID` if absent. Prints
`OK DEL <id> <removed_connectors>`.

### `UNDO`
Rollback last mutating command (ADD/MOVE/STYLE/LINK/DEL/CANVAS). Prints
`OK UNDO <cmd>` or `ERR EMPTY_HISTORY` if stack empty. Undo stack depth <= 64:
oldest entries dropped when exceeded. Redo is not supported.

### `QUERY <mode> [args]`
- `QUERY ID <id>` -> `OK QUERY <id> <kind> <x> <y> <w> <h> <style> <layer> <deg_out> <deg_in>`
  or `ERR NO_ID`.
- `QUERY BOX <x> <y> <w> <h>` -> `OK QUERY <k>` then `k` lines
  `<id> <x> <y>` for elements fully contained in the query box, ordered by
  ascending `y`, then `x`, then `id`. `k` may be 0.
- `QUERY LAYER <layer>` -> elements at that layer, ordered by id ascending.
- `QUERY KIND <kind>` -> elements of that kind ordered by area descending then id.
- `QUERY NEAR <x> <y>` -> up to 5 elements ordered by squared euclidean distance
  from center point to element center, then id ascending; prints
  `OK QUERY <k>` then `<id> <dist2>` lines.
Bad mode -> `ERR BAD_MODE`.

### `RANK <k>`
Top-k elements by `(area desc, style desc, id asc)`; `k` in `0..100`. Prints
`OK RANK <k>` then `<id> <area> <style>` lines. `ERR BAD_ARG` if invalid.

### `STATS`
Prints a 7-line block:
```
OK STATS
count <n>
area_total <sum>
area_mean <floor integer mean or 0>
area_max <max or 0>
links <n>
kinds <SHAPE> <IMAGE> <ICON> <NOTE>
```
Integers only, floor mean computed on non-negative totals.

### `EXPORT`
Prints `OK EXPORT <w> <h> <n> <links>` then one `<layer> <id> <kind> <x> <y> <w> <h> <style>`
line per element ordered by layer ascending then id ascending.

## Error codes
`ERR BAD_CMD`, `ERR BAD_ARG`, `ERR BAD_KIND`, `ERR BAD_MODE`, `ERR DUP_ID`,
`ERR NO_ID`, `ERR OUT_OF_BOUNDS`, `ERR DUP_LINK`, `ERR SELF_LINK`,
`ERR EMPTY_HISTORY`, `ERR NO_CANVAS`.
