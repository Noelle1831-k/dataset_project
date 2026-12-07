# Photo Collage Layout Maker (Model B)

A line-oriented symbolic collage engine. All dimensions and scores are integers.
Blank lines are ignored; `EXIT` and `QUIT` terminate with status 0. Invalid input
prints one canonical `ERR <CODE>` line and leaves committed state unchanged.

## Commands

- `CREATE id=<id> name=<name> canvas=<W>x<H> [capacity=<1..64>]`
  Defines a layout template. Capacity defaults to 4.
- `PLACE id=<id> template=<id> slot=<n> x=<n> y=<n> w=<n> h=<n>`
  Adds a photo layer in a unused bingo-style slot. The frame must fit the canvas.
- `ADJUST id=<id> [x=<n>] [y=<n>] [w=<n>] [h=<n>]`
  Changes one or more frame values after validating the final inside-canvas frame.
- `STYLE id=<id> border=<0..32> effect=<none|mono|warm|cool|vignette>`
  Sets a border width and symbolic effect.
- `ROLLBACK [steps=<n>]`
  Restores the state before the last n successful mutations. Default 1.
- `FILTER [template=<id>] [effect=<name>] [min_w=<n>] [max_w=<n>]
  [min_area=<n>] [max_area=<n>] [sort=<area|width|height|slot|id>] [limit=<n>]`
  Prints matching layers in deterministic sorted order. Output is a leaderboard
  when `limit` is supplied (default 20).
- `REPORT template=<id>`
  Prints integer rollup metrics for all photos in a template.

## Output contracts

- `OK CREATE id=<id> slots=<n>`
- `OK PLACE id=<id> template=<id> slot=<n> area=<n>`
- `OK ADJUST id=<id> frame=<x>,<y>,<w>,<h> area=<n>`
- `OK STYLE id=<id> border=<n> effect=<name>`
- `OK ROLLBACK steps=<actual> remaining=<snapshots-left>`
- `OK FILTER matched=<n>` followed by zero or more
  `PHOTO id=<id> template=<id> slot=<n> frame=<x>,<y>,<w>,<h> border=<n> effect=<name> area=<n>`
- `SUMMARY template=<id> count=<n> area=<n> coverage_bp=<n> mean_area=<n> median_area=<n> p90_area=<n> outliers=<n> border_sum=<n>`

`coverage_bp` is sum-of-layer-areas * 10000 / canvas-area, floored. Layers may
overlap, so the value can exceed 10000. Median uses floor of the middle average.
P90 uses the nearest-rank integer percentile. An outlier is a layer whose area
is strictly greater than twice the floor mean. Sort ties resolve by template,
slot, then id; the `id` sort resolves ties by template then slot.

## Error codes

`SYNTAX`, `BAD_ARG`, `RANGE`, `EXISTS`, `NOT_FOUND`, `FULL`, `EMPTY`.
Commands never crash on malformed input and always return process status 0
except for EOF/EXIT termination.
