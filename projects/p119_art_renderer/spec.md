# ArtRenderer — Symbolic Layer Rendering Engine

Deterministic stdin -> stdout CLI that renders layered pixel canvases. Colours are
single-channel integers in `0..255`; intensities and coverage use basis points in
`0..10000`. All arithmetic is integer only (truncation toward zero), so Python,
JavaScript, C++ and C produce byte-identical output.

## Protocol

One command per line, whitespace separated, blank lines ignored, `QUIT` or EOF
exits with code `0`. Every invalid input prints `ERR <CODE>` and keeps the engine
alive. Error codes: `ARGS`, `SYNTAX`, `UNKNOWN_CMD`, `ID`, `ID_EXISTS`, `RANGE`,
`VALUE`, `LIMIT`.

## Commands

| Command | Arguments | Output |
| --- | --- | --- |
| `CREATE` | `id w h base texture stroke` | `OK CREATE <id>` |
| `SET` | `id x y color` | `OK SET <id>` |
| `FILTER` | `id KIND strength` | `OK FILTER <id> <KIND>` |
| `PALETTE` | `id NAME` | `OK PALETTE <id> <NAME>` |
| `STATS` | `id` | `LAYER ...` + `STATS ...` |
| `RANK` | `k` | `RANK <pos> <id> <score>` lines |
| `UNDO` | `n` | `UNDO <applied> <remaining>` |
| `DEL` | `id` | `OK DEL <id> <layer_count>` |

## Creation semantics

`CREATE` rejects duplicate ids (`ID_EXISTS`), more than 64 live layers (`LIMIT`),
`w`/`h` outside `1..64`, `w*h > 4096`, `base` outside `0..255`, `texture` outside
`0..10000` and `stroke` outside `1..32` (`RANGE`).

Initial pixels are seeded deterministically: `seed = 7`, then
`seed = (seed*131 + code(id[i])) mod 2147483647`; for each pixel
`seed = (seed*48271) mod 2147483647`, `wave = (seed mod 201) - 100`,
`amp = texture/500`, `delta = trunc(wave*amp/100)`, pixel = `clamp(base + delta)`.
No RNG, clock or external I/O is involved.

## Filters

`KIND` is one of `INVERT`, `BLUR`, `POSTER`, `EDGE`. Each filter computes a target
per pixel and blends `c' = c + trunc((target - c) * strength / 10000)`, so
`strength = 0` is always a no-op and `10000` applies the kernel fully.

- `INVERT`: target `255 - c`.
- `BLUR`: mean of the square neighbourhood with radius `1 + strength/4000`.
- `POSTER`: bucket `c*L/256` mapped to `bucket*255/(L-1)`, `L = 2 + texture/2000`.
- `EDGE`: `|4*c - up - down - left - right|` with clamped borders.

A successful filter raises `texture` by `strength/200` (capped at 10000).

## Palettes

`MONO` is identity, `SEPIA` maps `c*10/11 + 23`, `COOL` maps `c*4/5`, `WARM` maps
`c + (255-c)/4`. Every mapping is clamped to `0..255`.

## Scoring and ranking

`mean = total/count`, `ink = count(c > 127)`, `ink_bps = ink*10000/count` and

`score = mean*2 + ink_bps/50 + texture/20 + stroke*3 + (max-min)/8 + edits`.

`RANK k` sorts by `score` descending then id ascending (byte-wise), emits the
first `k` positions, and prints `RANK_EMPTY` when no layer exists.

## Statistics

`STATS` prints `LAYER <id> <w> <h> <palette>` then
`STATS <id> cnt <n> min <v> max <v> mean <v> med <v> var <v> ink <bps> score <v>`
where `med` is the middle value (floor mean of the two middles for even counts) and
`var` is the population variance floor.

## History

Every accepted mutation pushes a full pre-image snapshot. `UNDO n` pops up to `n`
snapshots (bounded by 256 retained entries and the available depth) and reports how
many were applied plus the remaining depth. Deletes are undoable because the removed
layer is snapshotted.
