# Code Efficiency Analyzer (Model-B cohort)

Headless stdin -> stdout protocol engine. One command per line, blank lines
ignored, `EXIT`/`QUIT`/EOF terminate with status 0. All numbers are exact
integers: scores are basis points `0..10000`, no floating point is used.

## Records
A record models one analysed code snippet:
`id` (1..99999, unique), `lang` in `PY|JS|CPP|C`, `time` (1..2000000000
abstract operations at scale 1024), `space` (0..1000000000 units), `loops`
(0..12 nested loops), `depth` (0..32 call depth). Registration order is kept
as `seq` and is the final tie-break key everywhere.

## Derived values (integer only)
```
class(time): <=1024 LINEAR | <=32768 LOGLINEAR | <=262144 QUADRATIC
             <=2097152 CUBIC | else EXPONENTIAL
pen_time  = min(4000,  time  * 4000 // (time  + 4096))
pen_space = min(3000,  space * 3000 // (space + 2048))
pen_loops = min(1200,  loops * 150)
pen_depth = min(1200,  depth * 75)
eff       = max(0, 10000 - (pen_time + pen_space + pen_loops + pen_depth))
verdict   = >=8500 OPTIMAL | >=6500 GOOD | >=4000 FAIR | >0 POOR | CRITICAL
```
Every penalty is computed on non-negative integers with floor division, so
Python `//`, C `/`, C++ `/` and JS `Math.floor(a/b)` agree bit for bit.

## Commands
- `REGISTER id=.. lang=.. time=.. space=.. loops=.. depth=..`
  -> `OK REGISTER <id> eff=<e> class=<C> seq=<n>`
- `UPDATE id=.. field=.. value=..` (field in time|space|loops|depth)
  -> `OK UPDATE <id> <field>=<v> eff=<e>`
- `REMOVE id=..` -> `OK REMOVE <id>`
- `ROLLBACK n=..` undo the last n mutations (clamped to journal size, at
  least one entry required) -> `OK ROLLBACK undone=<k> size=<left>`
- `FILTER [lang=] [class=] [min_eff=] [max_eff=] [sort=id|eff|time|space]
  [order=asc|desc]` -> `FILTER count=<n>` then
  `<id> <lang> eff=<e> class=<C> time=<t> space=<s>` lines, tie-break id asc.
- `LEADERBOARD top=<k> [metric=eff|time|space]` -> `LEADERBOARD count=<n>`
  then `<rank> <id> <metric>=<v> eff=<e>`; metric desc, then eff desc,
  time asc, space asc, id asc.
- `REPORT id=..` -> `REPORT <id> lang=<L> time=<t> space=<s> loops=<l>
  depth=<d> class=<C> eff=<e> total=<t+s> verdict=<V>`
- `INSPECT` -> `INSPECT count=<n> mean_eff=<m> median_eff=<md>
  p90_eff=<p> outliers=<o> mutations=<mu> journal=<j>`
  mean is floor, median of even n is floor of the two middle values, p90 is
  the nearest-rank index `max(0, (90*n+99)//100 - 1)`, outliers are records
  with `eff < 4000`.
- `EXIT` / `QUIT` -> stop, exit 0.

## Errors
Every bad input prints exactly one `ERR <CODE>` line and continues; the
process exit code is always 0. Codes: `ERR SYNTAX` (malformed token), `ERR
UNKNOWN` (unknown verb), `ERR BAD_ARG` (missing/!typed argument), `ERR RANGE`
(numeric out of bounds), `ERR DUPLICATE` (id already registered), `ERR
NOT_FOUND` (unknown id), `ERR IMMUTABLE` (field cannot be updated), `ERR
JOURNAL_EMPTY` (nothing to roll back).
