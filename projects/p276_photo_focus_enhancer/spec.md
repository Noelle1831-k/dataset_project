# Photo Focus Enhancer

A deterministic stdin/stdout image-processing engine. Images are symbolic 8-bit
pixel grids; no media libraries or files are used. All arithmetic is integer
arithmetic. Blank lines are ignored, `QUIT` and EOF terminate with status 0.

## Commands

- `LOAD id w h seed` creates `id` (1..16 lowercase letters, digits or `_`).
  `w,h` are 1..64 and `w*h <= 4096`; `seed` is 0..1000000000. Pixel `(x,y)`
  is `((seed % 256) * 73 + (y*w+x) * 37 + 19) % 256`.
  Reply: `OK id w h` or `ERR BAD_ID|SIZE|SEED|EXISTS|ARGS|INT`.
- `SET id x y value` changes one pixel and pushes a snapshot. Reply:
  `OK id x y old new`.
- `ENHANCE id radius strength` applies an unsharp mask in one pass using an
  integral-image local mean. `radius` is 1..3, `strength` 0..400 (percent).
  For each pixel, `avg = neighborhood_sum // neighborhood_count` and
  `delta = old - avg`; the adjustment is `delta*strength//100`, computed with
  explicit sign handling. Results are clamped to 0..255. A nonzero strength
  pushes a snapshot. Reply: `OK id changed sum`.
- `UNDO id` restores the newest snapshot for that image. Reply:
  `OK id remaining sum` or `ERR NO_UNDO`.
- `SCAN id min max` prints matching pixels in row-major order as
  `P x y value`, followed by `END count`. Bounds are 0..255 inclusive.
- `STATS id` prints `STATS id count min max sum mean focus`, where mean is
  `sum // count` and focus is the sum of absolute horizontal and vertical
  neighbor differences.
- `RANK k` prints the top `k` images sorted by focus descending and then by
  image id ascending: `RANK position id focus sum`, followed by `END count`.

Malformed input never crashes: the engine prints one `ERR CODE` line and
continues. Unknown ids produce `ERR NO_IMAGE`. Bad numeric tokens produce
`ERR INT`; out-of-domain values use the command-specific code.
