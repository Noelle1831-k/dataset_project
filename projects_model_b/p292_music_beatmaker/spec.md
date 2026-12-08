# Music Beatmaker CLI Specification

A symbolic 16-64 step drum grid. One command per non-empty stdin line; every response is
one or more stdout lines. Malformed commands print `ERR <CODE>` and never stop the engine.
`EXIT`, `QUIT`, or EOF ends with status 0.

## Commands

* `DEFINE id=<word> sound=<kick|snare|hat|clap|tom> steps=<8..64> [velocity=<1..127>]`
  Creates an empty pattern; default velocity is 100. Duplicate ids are `ERR EXISTS`.
* `PLACE id=<word> step=<0..steps-1> [velocity=<1..127>]`
  Adds or replaces one hit. Unknown ids are `ERR NOT_FOUND`. Output includes hit count;
  a second `ALERT DENSE ...` line appears when hits reach half the grid (rounded up).
* `REMOVE id=<word> step=<0..steps-1>` clears an occupied step. Empty steps are
  `ERR EMPTY_STEP`.
* `CONFIG bpm=<40..240> swing=<0..100> quantize=<0|1|2|4|8>`
  Sets global groove metadata. All three fields are required.
* `FILTER [sound=<...>] [min_hits=<0..64>] [max_hits=<0..64>] [order=<id|hits|density|velocity|energy>] [top=<1..100>]`
  Lists matching patterns. Metric orders sort descending then by id ascending; `top`
  limits the result. An empty result is `NONE`.
* `ROLLBACK count=<0..100000>` restores the state preceding the last `count` successful
  mutations. `count=0` is a no-op. Excess count is `ERR RANGE`; history is then truncated.
* `REPORT id=<word>` prints one pattern summary.
  `REPORT mode=summary` prints global rollups.
  `REPORT mode=leaderboard metric=<hits|density|velocity|energy> [top=<1..100>]`
  prints ranked lines.

## Canonical metrics

`density = hits * 10000 // steps` (basis points), `velocity = sum(hit velocities) // hits`
(or 0), and `energy = density + velocity*10 + swing*2 + bpm//10`. All arithmetic is
non-negative integer arithmetic. Sorted summaries use median hit counts and the nearest-rank
90th percentile. Ties always resolve by id ascending.
