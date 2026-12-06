# Travel Tracker Lite -- CLI Protocol Spec

The engine reads one command per line from stdin, writes results to stdout, and
exits with status 0 at EOF. Blank / whitespace-only lines are ignored. A line
whose first token is `QUIT` terminates the loop without output. All integer
arithmetic is exact; every number printed is a non-negative integer produced
without floating point.

A trip is `(id, dest, start, end, budget, score, acts)`:

* `id`   : 1..16 chars, `[A-Za-z0-9_]`, unique
* `dest` : 1..16 chars, `[A-Za-z0-9_]`
* `start`, `end` : integers in `0..3650` with `start <= end`
* `budget`: integer cents in `0..10000000`
* `score` : integer in `0..100`
* `acts`  : 0..8 unique tokens of 1..12 chars `[A-Za-z0-9_]`

Capacity is 64 trips; the undo stack holds at most 64 snapshots (oldest is
discarded when full). The fixed planning day is `TODAY = 1000` (no wall clock).

Trip status relative to `TODAY`:
`PAST` if `end < TODAY`, `FUTURE` if `start > TODAY`, else `ACTIVE`.

A trip is flagged when `budget > 200000`, or `score < 50`, or
(`start > TODAY` and `start - TODAY <= 14`).

## Commands

### ADD id dest start end budget score [acts]
`acts` is a comma-separated list, or `-` for none. On success the pre-state is
pushed to the undo stack and the reply is `OK ADD <id>` followed by `COUNT <n>`.
Validation order: SYNTAX, ID, DEST, RANGE, BUDGET, SCORE, ACT, EXISTS, CAPACITY.

### UPD id budget score
Updates both numeric fields of an existing trip, pushing a snapshot first.
Replies `OK UPD <id>` then `COUNT <n>`. Errors: SYNTAX, ID, BUDGET, SCORE, MISSING.

### DEL id
Removes a trip after pushing a snapshot. Replies `OK DEL <id>` then `COUNT <n>`.
Errors: SYNTAX, ID, MISSING.

### UNDO [steps]
`steps` defaults to 1 and must satisfy `1 <= steps <= stack depth`; exactly
`steps` snapshots are popped and the last popped snapshot is restored (so a
full rollback replays the earliest recorded state). Replies `OK UNDO <steps>`
then `COUNT <n>`. Errors: SYNTAX, UNDO.

### LIST mode
`mode` is one of `ALL`, `PAST`, `FUTURE`, `ACTIVE`, `FLAGGED`. Matching trips are
emitted ordered by `start`, then `end`, then `id`; each line is
`TRIP <id> <dest> <start> <end> <status> <budget> <score> <nacts> <acts>` where
`acts` is comma-joined or `-`. The block ends with `COUNT <matched>`. Errors:
SYNTAX, MODE.

### TOP k
`1 <= k <= 64`. Ranking key: `score` descending, then `budget` ascending, then
`id` ascending. Emits `RANK <pos> <id> <score> <budget>` for
`m = min(k, count)` rows, then `TOPN <m>`. Errors: SYNTAX, K.

### STATS
Emits a fixed 13-line report, in order:

```
TOTAL <n>
PAST <n>
FUTURE <n>
ACTIVE <n>
BUDGET <sum of all budgets>
AVGBUDGET <floor(sum / n), 0 when empty>
MEDIANBUDGET <median, even size => floor((lo + hi) / 2)>
MAXSCORE <max score, 0 when empty>
AVGSCORE <floor(sum scores / n), 0 when empty>
DURATION <sum of end - start + 1>
FLAGGED <flagged trips>
OUTLIERS <trips with budget > 2 * median and budget > 0>
FAVACT <most frequent activity, lexicographic tie-break, - when none> <count>
```

## Errors
Invalid input never crashes: a single line `ERR <CODE>` is printed and the loop
continues. Codes: `SYNTAX`, `ID`, `DEST`, `RANGE`, `BUDGET`, `SCORE`, `ACT`,
`EXISTS`, `MISSING`, `CAPACITY`, `UNDO`, `MODE`, `K`.
