# Traffic Watcher - Model-B Contract

## Purpose and interface
Traffic Watcher is a deterministic line-protocol engine for monitoring road segments.
It reads commands from standard input and writes one or more result lines to standard
output. Blank lines are ignored. `EOF` and `EXIT` both terminate with status code 0.
Every malformed or rejected request produces exactly one `ERR <CODE>` line and the
process continues with status code 0.

Tokens are whitespace separated. The first token is the case-insensitive command.
Remaining tokens must have the form `key=value`; keys are case-insensitive and may
appear only once. Values are canonical integers or compact identifiers (letters,
digits, `_`, `.`, `:`, `-`). No quoting, comments, files, network access, clocks or
randomness are used.

## Segment state
A segment has a unique `id`, a non-empty `name`, and three non-negative integers:
`speed` in `0..200` km/h, `flow` in `0..10000` vehicles/hour, and `occ` in
`0..10000` basis points of occupancy. Repeated observation text is always rebuilt
from these canonical fields.

The congestion score is exact integer arithmetic:
```
speed_gap_bp = min(10000, max(0, 100 - speed) * 100)
flow_pressure_bp = min(10000, flow * 2)
score = min(10000, (occ * 6 + speed_gap_bp * 3 + flow_pressure_bp) / 10)
```
The final division is non-negative floor division. Scores classify as:
`FREE` for `< 2500`, `BUSY` for `< 5000`, `HEAVY` for `< 7500`, and
`GRIDLOCK` for `>= 7500`. Comparisons are strict except the final threshold.

## Commands
### REGISTER id=<id> name=<name> speed=<int> flow=<int> occ=<int>
Adds a segment. Requires all five keys and rejects unknown keys. Duplicate id is
`ERR DUP`. Output: `OK REGISTER id=<id> status=<status> score=<score>`.
The change is recorded for rollback.

### UPDATE id=<id> speed=<int> flow=<int> occ=<int>
Requires all four keys, rejects unknown keys, and replaces all observations.
Output: `OK UPDATE id=<id> status=<status> score=<score>`. Unknown id is
`ERR NOT_FOUND`. Name is preserved. The previous full state is journalled.

### REMOVE id=<id>
Requires exactly `id`. Output: `OK REMOVE id=<id>`. Unknown id is
`ERR NOT_FOUND`; the removed state is journalled for restoration.

### ROLLBACK steps=<int>
Applies the inverse of the last `steps` successful mutations, newest first.
`steps` is `1..8`; it may not exceed the number of recorded mutations (`ERR ARG`).
A missing, malformed or zero step count is `ERR ARG`. If no mutations exist,
return `ERR EMPTY`. ROLLBACK itself is not journalled. Output:
`OK ROLLBACK applied=<n> remaining=<journal depth>`.

### FILTER [status=<status>] [min_speed=<int>] [max_speed=<int>] [min_occ=<int>] [max_occ=<int>] [limit=<int>]
All keys optional, at most once, and no others. Bounds are inclusive. Speed bounds
are `0..200`, occupancy bounds `0..10000`, and `limit` is `1..20` (default 20).
Results sort by descending score and then ascending id. Output begins with
`OK FILTER count=<number of matches before limit>`, followed by one line per emitted
segment: `ROW id=<id> score=<score> status=<status> speed=<speed> occ=<occ>`.

### LEADERBOARD [top=<int>]
`top` is optional, defaults to 5, and must be in `1..20`. Output begins with
`OK LEADERBOARD count=<number of segments before limit>`, then ranked lines
`RANK rank=<1-based> id=<id> score=<score> status=<status>` ordered by descending
score and ascending id.

### REPORT [id=<id>]
With no keys, output one aggregate line:
`OK REPORT count=<n> free=<n> busy=<n> heavy=<n> gridlock=<n> avg_speed=<n> avg_occ=<n> avg_score=<n> median_speed=<n> p90_score=<n> top_id=<id-or-dash>`.
Aggregates use floor integer means. Median speed uses the lower median for an even
count; p90_score uses nearest-rank index `ceil(0.9 * n) - 1`. `top_id` is the
leaderboard first place, or `-` when empty.
With `id=<id>`, output `OK REPORT id=<id> name=<name> speed=<n> flow=<n> occ=<n> score=<n> status=<status>`.
Unknown ids and unknown keys are errors.

### EXIT
Stops processing with exit code 0 and no output. A trailing payload is `ERR ARG`
and processing continues; `EOF` still exits normally.

## Error codes
`ERR SYNTAX` for malformed tokens or command spelling; `ERR ARG` for missing,
unknown or inconsistent arguments; `ERR RANGE` for a numeric value outside its
declared type bounds; `ERR DUP` for an existing id; `ERR NOT_FOUND` for an absent
id; `ERR EMPTY` when rollback has no history. All errors keep exit code 0.

## Determinism
There is no locale-sensitive formatting, timestamps, RNG, floating point, or
reflection. All arithmetic is non-negative integer arithmetic and all ordering uses
the two fixed keys described above.
