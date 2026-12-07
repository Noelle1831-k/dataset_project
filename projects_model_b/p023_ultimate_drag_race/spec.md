# Ultimate Drag Race — deterministic CLI spec (Model-B)

Pure `stdin -> stdout`. Blank lines are ignored. Every line is one command; every
malformed input answers `ERR <CODE>` and the process keeps running. `EXIT`
(or EOF) terminates with status `0`.

## Commands

| Command | Keys | Validation |
|---|---|---|
| `INIT` | `track=<200..2000>` | resets garage + journal |
| `REGISTER` | `id=<1..8 chars> accel=<1..100> top=<100..400> grip=<1..100>` | ≤ 64 cars |
| `LOADOUT` | `id=<id> nitro=<0..3>` | id must exist |
| `RUN` | `id=<id>` | one deterministic pass |
| `ROLLBACK` | `steps=<1..64>` | needs that much history |
| `LEADERBOARD` | `[limit=<1..64>] [min_top=<100..400>]` | needs ≥ 1 ranked car |
| `EXIT` | none | stops with code 0 |

Commands are case-sensitive uppercase. Keys are lowercase. Tokens are exactly
`key=value`; duplicate, unknown, missing or extra keys are `ERR SYNTAX`.
Numeric garbage/out-of-range values are `ERR BAD_ARG`, bad identifiers are
`ERR BAD_ARG`.

## Physics (integer only)

```
step  = accel + grip // 4
cap   = top + 40
boost = nitro * 30
speed = min(cap + boost, speed + step)
dist += speed
```

Ticks stop when `dist >= track`; the 200-tick guard is unreachable by
construction. `score = track * 10000 // ticks` (basis points).

## Outputs

- `OK INIT track=<n>`
- `OK REGISTER id=<id> class=<STREET|GRIP|TOP_FUEL>`
- `OK LOADOUT id=<id> nitro=<n>`
- `OK RUN id=<id> ticks=<t> score=<bp> best=<b>`
  - `ALERT id=<id> kind=RECORD_PACE` when the pass improves on the prior best
  - else `ALERT id=<id> kind=NITRO_BURN` when nitro > 0
- `OK ROLLBACK steps=<k> racers=<n>`
- `LEADERBOARD count=<n> mean_ticks=<m> median_ticks=<md>`
  followed by `RANK <i> id=<id> best=<t> score=<bp> runs=<n>`
- `ERR NO_INIT | UNKNOWN_CMD | SYNTAX | BAD_ARG | NOT_FOUND | DUPLICATE_ID | CAPACITY | EMPTY | ROLLBACK_EMPTY`

Ranking order: `best` ascending, then `score` descending, then `id` ascending.
Cars without a completed run are not ranked. `mean`/`median` are computed over
the ranked best times with non-negative floor division. Journal snapshots are
taken after every successful mutation (INIT included); `ROLLBACK steps=k`
restores the state `k` mutations back and truncates history.
