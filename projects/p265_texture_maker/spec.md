# p265_texture_maker — deterministic texture grid engine

## State

A single square-free 8-bit canvas: width `W` (1..64), height `H` (1..64), pixel values `0..255`.
Every mutation is preceded by a full-canvas snapshot pushed on the undo stack (depth cap 64).

## Commands (stdin -> stdout, blank lines ignored, `QUIT`/EOF exit 0)

| Command | Syntax | Success output |
| --- | --- | --- |
| NEW | `NEW w h base` | `OK NEW w h` |
| SET | `SET x y v` | `OK SET x y` |
| RECT | `RECT x0 y0 x1 y1 v` | `OK RECT painted` |
| NOISE | `NOISE seed amp cell` | `OK NOISE painted` |
| BLEND | `BLEND mode x0 y0 x1 y1 v alpha` | `OK BLEND painted` |
| UNDO | `UNDO n` | `OK UNDO restored` |
| STAT | `STAT x0 y0 x1 y1` | `STAT min max mean sum count` |
| RANK | `RANK k` | `RANK n v1 c1 v2 c2 ...` |
| STATS | `STATS` | `STATS w h sum mean distinct seamh seamv` |

`mean` is floor division on non-negative sums. `RANK` sorts by count descending, then
pixel value ascending, and emits at most `k` pairs (1 <= k <= 16).

`NOISE seed amp cell` walks every pixel; block coordinates `x // cell`, `y // cell` feed an
exact integer hash `mix_hash`; the resulting signed offset `in [-amp, amp]` is added and the
pixel clamped to `0..255`.

`BLEND` computes the target value per mode (`SET`=v, `ADD`=cur+v, `MUL`=cur*v/255,
`SUB`=cur-v), clamps it to `0..255`, then applies basis-point alpha:
`new = (cur*(10000-alpha) + target*alpha) // 10000`.

`seamh`/`seamv` are the wrap-around absolute difference sums between the left/right and
top/bottom borders — the seamless-tiling metric.

## Errors

All failures print one token line and exit code stays 0:

`ERR NO_CANVAS`, `ERR ARG`, `ERR RANGE`, `ERR MODE`, `ERR UNKNOWN`.
