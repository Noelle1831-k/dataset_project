# Custom Filter Creator — CLI Engine Spec

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
Every invalid command prints exactly one `ERR <CODE>` line and keeps the session alive.

## State
- Up to 64 images and 64 filters, unique case-sensitive ids of 1..24 chars from `[A-Za-z0-9_-]`.
- An image is a `width x height` grid of integer luminance pixels `0..255`, `1 <= w,h <= 64`, `w*h <= 1024`.
- A filter preset stores `brightness` (-100..100), `contrast` (-100..100), `saturation` (0..200), `blur` (0..5).
- A history stack records image creation, filter creation and pixel mutation (APPLY) for UNDO.

## Pixel generation (IMAGE)
Lehmer generator: `state = seed % 2147483646 + 1`; repeat `w*h` times:
`state = (state*48271) % 2147483647`, emit `state % 256`.
Checksum: `h = (h*131 + pixel) % 1000000007`, starting at 0.

## Transform pipeline (APPLY / PREVIEW), integer only
1. brightness: `v = clamp(v + brightness, 0, 255)`
2. contrast: `v = clamp(128 + trunc((v-128)*(100+contrast), 100), 0, 255)`
3. saturation: let `m = floor(sum(v)/n)`; `v = clamp(m + trunc((v-m)*saturation, 100), 0, 255)`
4. blur radius r>0: one box pass, window `(2r+1)^2`, clamped edges, integer floor average.
`trunc(a,b)` for `b>0` truncates toward zero (negative numerator handled explicitly).

## Metrics
`checksum`, `mean = sum//n`, `min`, `max`, lower `median` (sorted index `(n-1)//2`).

## Commands
- `IMAGE id w h seed` -> `OK IMAGE id w h checksum`
- `FILTER fid brightness contrast saturation blur` -> `OK FILTER fid brightness contrast saturation blur`
- `APPLY iid fid` -> mutates grid, pushes undo, `OK APPLY iid fid checksum mean min max`
- `PREVIEW iid fid` -> pure computation, `OK PREVIEW iid fid checksum mean min max`
- `QUERY iid` -> `OK QUERY iid w h checksum mean min max median`
- `HIST iid bins` (1..16) -> `HIST iid bins` then `bucket count` lines, `bucket = v*bins//256`
- `RANK metric k` (metric: mean|range|checksum|median) -> `RANK metric shown` then
  `pos id value` lines; value descending, tie id ascending; `shown = min(k, image_count)`.
- `UNDO` -> `OK UNDO KIND id` (KIND in IMAGE|FILTER|APPLY) or `ERR EMPTY_HISTORY`
- `STATS` -> `OK STATS images filters pixels applies undos avg_mean` where avg_mean is
  `sum(current image means)//images` (0 when empty).

## Errors
`ERR SYNTAX` (wrong token count / unknown command), `ERR ARG` (non-integer or bad id),
`ERR DOMAIN` (integer out of allowed range), `ERR EXISTS`, `ERR NOTFOUND`,
`ERR CAPACITY`, `ERR EMPTY_HISTORY`, `ERR UNKNOWN_CMD`.
