# AstroViewer — headless celestial catalog engine (Model-B cohort)

Line protocol on stdin -> stdout. One command per line, whitespace separated
`key=value` arguments. Blank lines are ignored. `EOF`, `EXIT` and `QUIT`
terminate the engine with status 0. Every malformed input answers a single
`ERR <CODE>` line and the engine stays alive with exit status 0.

## Units (integer only, no floating point anywhere)

| field | meaning | domain |
|-------|---------|--------|
| `ra`  | right ascension, centidegrees | 0 .. 35999 |
| `dec` | declination, centidegrees | -9000 .. 9000 |
| `mag` | apparent magnitude x10 | -500 .. 600 |

Kinds: `STAR PLANET GALAXY NEBULA CLUSTER`.
An object is *visible* (naked eye) when `mag <= 60`.
Policy: a `PLANET` must satisfy `-50 <= mag <= 120`; other kinds are free
within the global magnitude window.
Capacity: at most 400 live objects.

## Commands

`REGISTER id=<id> name=<word> kind=<kind> ra=<int> dec=<int> mag=<int>`
: Insert a new object. Duplicate id -> `ERR DUP`; full catalog -> `ERR CAPACITY`.
  Output `OK REGISTER id=<id> count=<live>`.

`UPDATE id=<id> field=<name|kind|ra|dec|mag> value=<v>`
: Patch one field. Unknown id -> `ERR NOT_FOUND`, bad field -> `ERR ARG`,
  value outside range -> `ERR RANGE`, planet policy breach -> `ERR POLICY`.
  Output `OK UPDATE id=<id> field=<f> value=<decoded>`.

`REMOVE id=<id>`
: Delete one object. Output `OK REMOVE id=<id> count=<live>`.

`ROLLBACK n=<k>` with `1 <= k <= 100`
: Replay the last `k` journaled mutations in reverse order, then truncate the
  journal. `k` larger than the journal depth -> `ERR ROLLBACK` and no change.
  Rollback itself is never journaled.
  Output `OK ROLLBACK reverted=<k> count=<live>`.

`FILTER [kind=<kind>] [maglo=<int>] [maghi=<int>] [declo=<int>] [dechi=<int>] [sort=<mag|ra|id|name>] [limit=<k>]`
: Predicate scan over live objects. Bounds are inclusive and optional.
  `maglo > maghi` or `declo > dechi` -> `ERR RANGE`, `limit` outside 1..400 -> `ERR RANGE`.
  Sort is ascending on the requested key with `id` as the final tie-break.
  Output `OK FILTER matched=<m> shown=<s>` then `ROW ...` lines then `END FILTER`.

`TOP n=<k> metric=<bright|dim|north|south>`
: Ranked survey. `bright` = ascending mag, `dim` = descending mag,
  `north` = descending dec, `south` = ascending dec; ties break on ascending id.
  `n` outside 1..50 -> `ERR RANGE`, empty catalog -> `ERR EMPTY`.
  Output `OK TOP n=<k> shown=<s>` then `RANK pos=<p> id=<id> mag=<mag>` lines
  then `END TOP`.

`REPORT`
: Statistical rollup. Empty catalog -> `ERR EMPTY`.
  Output `OK REPORT total=<t> stars=<s> planets=<p> galaxies=<g> nebulas=<n> clusters=<c>`
  then `STAT mag_mean_x100=<m> mag_median_x10=<m> p90_x10=<p> visible=<v> faint=<f> outliers=<o>`
  then `END REPORT`.
  `mag_mean_x100` truncates toward zero; `p90_x10` is the nearest-rank 90th
  percentile (index `ceil(0.9*n)-1` of the ascending order); an outlier is an
  object with `|mag - median| > 250`.

## Error codes

`SYNTAX` unknown/malformed token or key, `ARG` missing or unusable argument,
`RANGE` numeric value out of window, `UNKNOWN_CMD` unknown verb,
`NOT_FOUND` absent id, `DUP` duplicate id, `CAPACITY` catalog full,
`POLICY` planet magnitude policy, `ROLLBACK` journal depth too small.

## Formatting

All output is ASCII, one record per line, integers printed with `%ld`-style
decimal notation (no padding, no `+` sign, no thousands separators).
