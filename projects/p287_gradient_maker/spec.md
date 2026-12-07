# Gradient Maker — CLI Engine Spec

Deterministic, integer-only line protocol. Blank lines are ignored. `QUIT` or EOF
terminates with exit code 0. Unknown verbs print `ERR CMD` and continue.

All geometry is expressed in integer percent (`0..100`); colors are 6-digit hex
(`RRGGBB`), normalized to uppercase. No floating point is used anywhere.

## Entity

A gradient has `id` (1..16 chars of `A-Z a-z 0-9 _ -`), `type` (`linear` or
`radial`), `angle` (int `0..360`), `opacity` (int `0..100`) and up to 8 color
stops. A stop is `pos` (int `0..100`) plus a hex color. Positions are unique;
assigning an existing position replaces that stop's color.

Limits: at most 64 gradients; history retains at most 128 snapshots (oldest
snapshot is dropped first).

## Commands

    DEF <id> <type> <angle> <opacity>
    STOP <id> <pos> <hex>
    SET <id> <field> <value>        field = type | angle | opacity
    DEL <id>
    UNDO [<k>]                      k defaults to 1
    SAMPLE <id> <n>                 n in 2..64
    TOP <k> <metric> [<filter>]
    STATS

### Validation order (first failure wins)

* `DEF`: ARG, ID, TYPE, RANGE (angle), RANGE (opacity), EXISTS, CAP
* `STOP`: ARG, ID, NOID, RANGE (pos), HEX, FULL
* `SET`: ARG, ID, NOID, FIELD, TYPE/RANGE
* `DEL`: ARG, ID, NOID
* `UNDO`: ARG, RANGE (`k` in `1..128`)
* `SAMPLE`: ARG, ID, NOID, RANGE (`n` in `2..64`), EMPTY (no stops)
* `TOP`: ARG, RANGE (`k` in `1..64`), METRIC, FILTER

`ARG` = wrong token count, `ID` = malformed id, `NOID` = unknown id,
`EXISTS` = duplicate id, `CAP` = 64 gradients already stored,
`FULL` = a ninth distinct stop, `EMPTY` = sampling a stop-less gradient.

## Output

    OK DEF <id>
    OK STOP <id> <pos> <stopcount>
    OK SET <id> <field> <value>
    OK DEL <id>
    OK UNDO <rolled_back>
    SAMPLES <n>            then n lines:  <pos> <hex>
    TOP <n>                then n lines:  <rank> <id> <metricvalue>
    STATS count=.. linear=.. radial=.. stops=.. meanop=.. medianspan=.. maxstops=.. meanlum=.. dark=.. bright=..

## Metrics, filters, sampling

* `stops` = stop count, `span` = max position minus min position (0 if < 2),
  `alpha` = opacity, `lum` = mean integer luminance over stops.
* Filters: `all`, `linear`, `radial`, `dark` (mean lum `< 128`), `bright` (`>= 128`).
* `TOP` sorts by metric descending, then by id ascending (ASCII). Only the first
  `k` rows are emitted.
* `SAMPLE` emits `n` ramp positions `pos[i] = floor(i * 100 / (n - 1))`.
  Channel interpolation between covering stops is integer, truncated toward
  zero: `a + ((b - a) * (p - apos)) / (bpos - apos)`. Positions outside the
  outermost stops clamp to the nearest stop color.
