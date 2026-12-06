# Photo Collage Layout Maker (deterministic CLI)

Pure stdin -> stdout line protocol. Blank lines ignored. `EOF` or `QUIT` exits 0.
All numbers are integers. Every error prints `ERR <CODE>` on stdout and keeps the
process alive (exit code stays 0).

Canvas: 1 <= W <= 80, 1 <= H <= 40. At most 64 photos.

## Grammar
- `CANVAS <w> <h>`  reset canvas (clears photos and undo history); prints `OK CANVAS <w> <h>`
- `ADD <id> <w> <h> [<x> <y>]`  add photo at explicit position, or first-fit scan when x,y omitted
- `MOVE <id> <x> <y> [<w> <h>]`  reposition (and optionally resize) a photo
- `STYLE <id> <border> <effect>`  border 0..8, effect 0..3 (0 none, 1 mono, 2 sepia, 3 blur)
- `REMOVE <id>`
- `UNDO [<steps>]`  steps defaults to 1
- `LIST [<effect>|-]`  filter by effect; default all
- `TOP <k>`  rank by area desc, then id asc; k 1..64, clamped to count
- `STATS`  aggregates for current canvas
- `EXPORT`  ASCII render: `EXPORT <w> <h>`, H rows, then `END`

## Identifiers
1..12 chars, first char ASCII letter, rest ASCII letters/digits/underscore.
Duplicate ids are rejected.

## Placement invariants
- photo w,h in 1..canvas width/height; x,y in 0..W-w / 0..H-h
- axis-aligned photos never overlap (strict positive-area intersection test)
- first-fit scan is row-major: y ascending outer, x ascending inner
- failed ADD/MOVE/STYLE/REMOVE leave state and undo history untouched

## Success output
- `OK ADD <id> <x> <y>`
- `OK MOVE <id> <x> <y> <w> <h>`
- `OK STYLE <id> <border> <effect>`
- `OK REMOVE <id>`
- `OK UNDO <steps> <remaining_history>`
- `LIST <n>` then `id x y w h border effect area` lines sorted by id asc
- `TOP <n>` then `id area` lines
- `STATS count=<c> area=<sum> coverage=<bps> mean=<int> median=<int> max=<int> borders=<sum> fx0=<n> fx1=<n> fx2=<n> fx3=<n>`
- `EXPORT <w> <h>`, rows of single characters, `.` empty and the uppercased first
  letter of the photo id otherwise, then `END`

coverage is basis points: floor(total_area * 10000 / (W*H)). mean is floor division,
median is the lower middle for odd counts and floor of the two middles for even counts.

## Errors
`E_CMD` unknown command, `E_SYNTAX` wrong token count, `E_ARG` malformed/non-integer
or out-of-range scalar, `E_ID` invalid identifier, `E_STATE` no canvas yet,
`E_DUP` duplicate id, `E_BOUNDS` rectangle outside canvas, `E_OVERLAP` collision,
`E_FIT` no free slot for auto placement, `E_LIMIT` photo capacity, `E_MISSING`
unknown id, `E_UNDO` not enough history.

`QUIT` with trailing tokens still exits cleanly.
