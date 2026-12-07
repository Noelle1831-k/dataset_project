# p139_graphics_editor — Model-B specification

Pure stdin -> stdout line protocol. Blank lines are ignored. `EXIT`, `QUIT`, or EOF
terminate with status 0. Every invalid input prints exactly one `ERR <CODE>` line and
leaves the process alive. Integer arithmetic only; no wall clock, randomness, files, or
external packages.

## Entity

An image document records id, width, height, background byte, brightness delta,
contrast delta, accumulated rotation, filter name, text count, total text length,
shape count, covered shape area, revision, checksum, and active/removed state.

Ids match `[A-Za-z][A-Za-z0-9_]{0,15}`. Width and height are `1..4096`,
background is `0..255`, brightness/contrast deltas are `-100..100`, text length is
`1..64` per annotation, shape size is `1..512`, and a document accepts at most 200
texts and 100 shapes. Filter names are `NONE`, `GRAY`, `SEPIA`, `BLUR`, `SHARPEN`.
Shape kinds are `RECT`, `CIRCLE`, `TRIANGLE`, `LINE`.

`ink = text_length * 10 + shape_area`. Shape area is the sum of `size * size`.
Checksum starts at `(w*100003 + h*100019 + bg*1009 + 17) mod 1000000007`.
After a successful edit the revision grows by one and the checksum becomes
`(old*131 + opcode*1009 + abs(a)*17 + abs(b)*13 + revision*37) mod 1000000007`.

## Commands

* `NEW <id> <w> <h> <bg>` — create an active document at revision 0.
* `EDIT <id> <OP> <args...>` — validate, journal the previous snapshot, then mutate.
  - `CROP <w> <h>` requires `1 <= new <= current` for both dimensions.
  - `RESIZE <w> <h>` accepts any in-range dimensions.
  - `ROTATE <degrees>` accepts `0`, `90`, `180`, `270`; it is relative. A 90/270 turn
    swaps width and height; stored rotation is `(old + degrees) % 360`.
  - `BRIGHT <delta>` and `CONTRAST <delta>` clamp the stored delta to `-100..100`.
  - `FILTER <name>` replaces the current filter.
  - `TEXT <x> <y> <length>` requires coordinates inside the current canvas.
  - `SHAPE <kind> <size>` adds covered area and increments the shape count.
* `REMOVE <id>` — soft-delete an active document (journaled and undoable).
* `UNDO <id> [n]` — restore the snapshot `n` revisions back; default `n=1`.
  `ERR EMPTY` means no snapshots, `ERR LIMIT` means `n` exceeds history.
* `INSPECT <id>` — canonical one-line `IMAGE ...` summary, including removed docs.
* `INSPECT STATS` — global integer rollup over all recorded documents:
  `STATS total=... active=... removed=... mean_w=... median_w=... p90_w=...
  mean_rev=... max_rev=... inksum=... outliers=...`.
* `FIND [filter...] [sort=<field>:<asc|desc>] [limit=<k>]` — default scope is active,
  default sort is `id:asc`, default limit 100 (valid 1..100). Filters accept
  `field=value` plus `w>=`, `h<=`, `rev>`, `ink<` style integer ranges. Fields:
  `id,w,h,bg,bright,contrast,rev,texts,textlen,shapes,area,ink,filter,state`.
  Output starts with `FOUND n=<count>` and is followed by `ROW` lines.
* `RANK <metric> <k>` — active top-k by `w`, `h`, `rev`, or `ink`, descending with
  ascending id tie-break. Output starts with `RANK metric=<metric> k=<k>`.

`FIND`/`RANK` row order is deterministic. A mean is non-negative integer floor
division. Median is the lower median. `p90` is index `(n-1)*90/100` of sorted widths.
An outlier is an active document whose ink exceeds the active mean ink.

## Error codes

`ERR SYNTAX`, `ERR TYPE`, `ERR RANGE`, `ERR ID`, `ERR EXISTS`, `ERR NOT_FOUND`,
`ERR EMPTY`, `ERR LIMIT`, `ERR STATE`, `ERR ARG`. Bad lines never mutate state.
