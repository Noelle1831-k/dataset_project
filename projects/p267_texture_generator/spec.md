# Texture Generator (p267)

Integer-first, deterministic pixel-grid texture engine. Every pixel value lives in `0..255`;
all arithmetic is exact integer arithmetic (floor division on non-negative numbers only).

## State
`layers` is an insertion-ordered map `id -> {w, h, seed, pixels}`. `history` is a stack of
snapshots (`id`, previous layer or `None`), one entry per accepted mutating command.

## Commands
| Command | Meaning |
| --- | --- |
| `LAYER id w h seed` | create layer, `1 <= w,h <= 64`, `0 <= seed <= 999999` |
| `SET id x y v` | set pixel, `v` in `0..255` |
| `FILL id x y w h v` | clipped rectangle fill, reports changed count |
| `NOISE id scale intensity` | hash noise, `scale 1..16`, `intensity 0..64` |
| `BLEND id mode src alpha` | `mix/add/sub/mul`, `alpha 0..1000`, equal dims |
| `TILE id` | 5-point wrap cross-fade (seamless tiling), reads the pre-command grid |
| `UNDO n` | pop `n` snapshots, `1 <= n <= 100`, must not exceed stack |
| `STATS id` | `min max sum mean median distinct checksum` |
| `RANK k` | top-k by sum desc, max desc, id asc |
| `HIST id` | 8 buckets over `0..255` (`v // 32`) |
| `QUIT` | exit 0 |

Success lines start with `OK <CMD> ...`, failures print exactly `ERR <CODE>` on stdout and
never change state; evaluation continues after every error. Codes:
`SYNTAX NOARGS BADARGS NOENT EXISTS RANGE DIM MODE STACK`.

Checksum: `cs = (cs * 131 + v + i) % 1000003` over row-major `i`, starting at 0.
Median: lower median `sorted[(n-1)//2]`. Mean: `sum // (w*h)`.
