# Panorama Stitcher (symbolic, deterministic)

Integer-only panorama canvas engine. Reads commands from stdin, writes results to
stdout, exits 0 on EOF or `QUIT`. Blank lines are ignored. Any invalid input
prints a single `ERR <CODE>` line and continues.

## Model
A *frame* is a photo tile placed on an unbounded integer canvas:
`id`, `x`, `y`, `w`, `h` (half-open rect `[x,x+w) x [y,y+h)`), and `lum`
(luminance in basis points, `0..10000`). At most 256 live frames.

## Commands
- `ADD <id> <x> <y> <w> <h> <lum>` -> `OK ADD <id> <x> <y> <w> <h> <lum>`
  id: 1..16 chars of `[A-Za-z0-9_-]`; `x,y` in `[-1000000,1000000]`, `w,h` in
  `[1,100000]`, `lum` in `[0,10000]`. Duplicate id -> `ERR DUP_ID`; full -> `ERR FULL`.
- `MOVE <id> <dx> <dy>` -> `OK MOVE <id> <x> <y>` (absolute new origin).
  Translation must keep the origin inside the coordinate bound, else `ERR RANGE`.
- `EXPOSE <id> <delta>` -> `OK EXPOSE <id> <lum>`; lum is clamped to `0..10000`.
- `ALIGN <tol>` -> `OK ALIGN <shifted> <total_shift> <seams> <span>`
  Frames are sorted by `(x asc, y asc, id asc)`, then walked as a chain: the
  cursor starts at the first frame's right edge; a frame whose x is left of the
  cursor is snapped to the cursor and its shift is journaled; a gap larger than
  `tol` counts as a seam. `span` is `max(x+w) - min(x)` over live frames.
- `QUERY <x0> <y0> <x1> <y1>` -> `OK QUERY <count> [<id> ...]`
  Half-open intersection with the query rect; ids sorted by byte order.
  Requires `x0<=x1`, `y0<=y1`, else `ERR RANGE`.
- `RANK <k>` -> `OK RANK <count> [<id> ...]`; order by area desc, lum desc, id asc.
- `STATS` -> `OK STATS <n> <area> <mean> <median> <min> <max> <span> <checksum>`
  mean is floor(total_lum / n); median is lower-middle for even counts;
  checksum is `sum(x*3 + y*5 + w*7 + h*11 + lum*13) mod 1000003` over live frames.
- `UNDO` -> `OK UNDO <replayed>`; replays the last mutation group in reverse
  (ADD is inverted by removal, MOVE and EXPOSE by restoring old values).
  Empty journal -> `ERR EMPTY_HISTORY`.

All arithmetic is exact integer arithmetic, so every language reports identical
bytes.
