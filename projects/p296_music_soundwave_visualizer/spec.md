# Music Soundwave Visualizer — CLI Specification

A deterministic symbolic audio-visualization engine. Input arrives on stdin,
one command per line. Blank lines are ignored. `QUIT` or EOF exits with code 0.
All numeric output is exact integer arithmetic; errors print `ERR <CODE>` on
stdout and never change the process exit code.

## Model

A store holds at most 64 tracks. A track has a short id, a title token, a
sample rate, a style, a view (zoom basis points, pan offset, rotation degrees)
and at most 512 integer amplitude samples in `[-10000, 10000]`. Mutations are
recorded on a bounded undo stack (256 entries).

## Commands

```
DEF <id> <title> <rate> <style>     -> OK DEF <id>
PUSH <id> <a1> ... <aN>             -> OK PUSH <id> <added> <count>
VIEW <id> <zoom> <pan> <rot>        -> OK VIEW <id> <zoom> <pan> <rot>
DROP <id>                           -> OK DROP <id>
SHOW <id>                           -> TRACK/METRIC/WAVE lines
TOP <k>                             -> TOP <n> then n ranked lines
STATS                               -> STATS tracks=... samples=... energy=... peak=... avg_count=... top=...
UNDO                                -> OK UNDO <kind> <id>
```

* `id`: 1..15 chars, ASCII letters/digits/underscore, unique.
* `title`: 1..31 chars, no whitespace. `rate`: 8000..192000.
* `style`: one of `neon`, `mono`, `magma`, `ice`.
* `PUSH`: 1..32 values per call; `-10000..10000`.
* `VIEW`: `zoom` 100..1600 (percent), `pan` 0..100000, `rot` -180..180.
* `TOP`: `k` 1..1000.

## Metrics (per track, integer only)

`count`, `peak = max |a|`, `energy = sum a*a`, `mean = trunc(sum a / count)`
(truncation toward zero), `rms = floor(sqrt(energy/count))`, `zcr` = strict
sign changes ignoring zero runs, `crest = 1000*peak/rms` (0 when rms is 0),
`median` = middle of sorted copy (mean of the two middles for even counts,
truncated).

## Wave rendering

`width = clamp((count*100)//zoom, 1, 64)`, `start = min(pan, count-width)`
(clamped at 0). The visible span is split into `width` equal column ranges;
each column prints the truncated mean of its samples. Rotation beyond +-90
degrees negates the column value. Characters: value 0 -> `_`, otherwise
`A/B/C/D` (or lowercase) for |v| in `[1,1500)`, `[1500,4000)`, `[4000,8000)`,
`>=8000`. Empty tracks render `-`.

## Ranking

`TOP` orders tracks by energy descending, then peak descending, then id
ascending. `STATS top` uses the same key on the whole store.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR NOT_FOUND`, `ERR DUPLICATE`,
`ERR FULL`, `ERR HISTORY_EMPTY`, `ERR UNKNOWN_CMD`.
