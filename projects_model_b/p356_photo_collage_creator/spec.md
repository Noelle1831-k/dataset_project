# Photo Collage Creator — Model-B CLI Specification

## Model
A collage is an integer canvas (`width`, `height`, `background`). Each placed photo is
an axis-aligned rectangle on the canvas with an identifier, position, size, rotation
metadata (`0|90|180|270`), and integer border. Geometry is pure integer arithmetic:
coverage and overlap are expressed in basis points (bp, 0..10000).

## Protocol
One command per non-blank stdin line; tokens are whitespace separated. Commands are
upper-case and identifiers are case-sensitive `[A-Za-z0-9_-]{1,16}`. `EXIT` and `QUIT`
stop with exit code 0; EOF also exits 0. Invalid input prints exactly one `ERR <CODE>`
line and processing continues. Codes: `SYNTAX`, `TYPE`, `ARG`, `RANGE`, `DUP`,
`NOT_FOUND`, `STATE`.

## Commands
- `CREATE <cid> <width> <height> <bg>` — bg is an integer `0..16777215`.
- `PLACE <cid> <iid> <x> <y> <w> <h>` — all values unsigned; placement must fit inside
  the canvas. Image identifiers are unique within the canvas. New placements use
  `rotation=0`, `border=0`. Every successful mutation records an undo snapshot.
- `ADJUST <cid> <iid> <field> <value>` — field is `x|y|w|h|rotation|border`; the
  resulting rectangle must remain inside the canvas and rotation must be a right angle.
- `REMOVE <cid> <iid>` — delete one placement.
- `ROLLBACK <cid> <steps>` — restore the state before the N-th most recent successful
  mutation; `1..history_depth`. The restored state becomes current and snapshots are
  consumed.
- `FILTER <cid> [min_w=N] [max_w=N] [rot=N] [border_min=N] [border_max=N]
  [sort=id|area|x|y] [limit=N]` — emits `COUNT n` then ordered `ITEM ...` lines.
  Default `sort=id`; area sorting is descending, others ascending, always tie-broken by
  `(x, y, image_id)`. `limit=0` means no limit.
- `REPORT <cid>` — emits one deterministic statistics line.

## REPORT fields
`images`, `area` (sum of rectangle areas), `coverage_bp` (capped 10000),
`overlap` (sum of pairwise rectangle intersection areas), `mean_area` (floor),
`median_area` (lower median), `p90_area`, `outliers` (area > 2*mean when n>=3),
and `score = max(0, coverage_bp - min(coverage_bp, overlap_bp*2))` where overlap_bp is
floor(overlap*10000/(width*height)); empty canvases report zeros.
