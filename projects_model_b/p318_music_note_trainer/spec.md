# Music Note Trainer — Model-B engine spec

Pure stdin -> stdout line protocol. Every line is one command; blank lines are ignored; `EXIT`
(alias `QUIT`) stops the engine with exit code 0. Invalid input never crashes: it prints a single
`ERR <CODE>` line and processing continues.

## Tokens

* Command word: first whitespace-separated token, must be uppercase and known.
* Arguments: `key=value` tokens, keys lowercase, no duplicates, no unknown keys, no missing
  required keys. Violations print `ERR SYNTAX`.
* Integers: optional leading `-`, then ASCII digits only. Range violations print `ERR ARG`.
* Entity ids: 1..12 chars from `[A-Za-z0-9_-]`; violations print `ERR ARG`.

## Commands

| Command | Arguments | Meaning |
|---|---|---|
| `REGISTER` | `id` `mode` (`NOTE`/`INTERVAL`) `level` 1..5 `seed` 0..9999 | create an exercise |
| `ANSWER` | `id` `value` 1..12 `latency` 0..60000 | score the next drill item |
| `INSPECT` | `id` | full state of one exercise |
| `FILTER` | `mode` (`ALL`/`NOTE`/`INTERVAL`) `min_level` `max_level` 1..5 | sorted exercise listing |
| `LEADERBOARD` | `k` 1..10 `by` (`ACCURACY`/`STREAK`/`ATTEMPTS`) | top-K ranking |
| `ROLLBACK` | `n` 1..50 | revert the last `n` journal transactions |
| `REPORT` | none | aggregate statistics |
| `EXIT`/`QUIT` | none | terminate with `OK EXIT` |

## Deterministic drill items

`signature = sum over id bytes of (index+1) * byte`, 0-based index starting at 1.
Item index `q` is the exercise's attempt counter *before* the answer (never negative).

```
NOTE:     expected = ((signature + seed + (q+1)*7 + level*5) % 12) + 1
INTERVAL: expected = ((signature + seed + (q+1)*5 + level*3) % 12) + 1
```

Accuracy is integer basis points: `10000 * correct / attempts` (floor), 0 when no attempts.
Correct answers build a streak; after `streak >= 3` and `level < 5` the level rises by one and the
streak resets. Wrong answers reset the streak.

## Output lines

```
OK REGISTER eid=<id> mode=<NOTE|INTERVAL> level=<l> items=<4+l>
OK ANSWER eid=<id> q=<q> expected=<e> value=<v> correct=<0|1> accuracy_bp=<bp> streak=<s> level=<l>
OK INSPECT eid=.. mode=.. level=.. seed=.. attempts=.. correct=.. accuracy_bp=.. streak=.. best_streak=.. latency_total=.. level_ups=.. status=ACTIVE
OK FILTER count=<n> mode=<m> min_level=<a> max_level=<b>   (then one ITEM line per match)
ITEM eid=.. mode=.. level=.. attempts=.. accuracy_bp=..
OK LEADERBOARD by=<BY> count=<n>                          (then one RANK line per entry)
RANK pos=<1..n> eid=.. value=<m> accuracy_bp=.. attempts=..
OK ROLLBACK reverted=<r> remaining=<m>
OK REPORT exercises=<n> attempts=<n> correct=<n> accuracy_bp=<bp> mean_latency=<n> median_latency=<n> p90_latency=<n>
OK EXIT
```

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR UNKNOWN_CMD`, `ERR NOT_FOUND`, `ERR DUPLICATE`, `ERR JOURNAL`.

* `ROLLBACK` when the journal is empty or `n` exceeds the number of recorded transactions.
* `REGISTER` on an existing id. `ANSWER`/`INSPECT` on an unknown id.

Statistics: mean latency is `total // count`; median uses the sorted sample at index `(count-1)//2`
for odd counts and the floor average of the two middles for even counts; p90 is the sorted sample
at index `(9*count + 9)//10 - 1`, clamped to the last index. All arithmetic is non-negative.
