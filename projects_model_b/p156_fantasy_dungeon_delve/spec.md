# Fantasy Dungeon Delve — Model-B CLI Spec

Deterministic, tick-based dungeon architect simulation. Pure `stdin -> stdout`.
Blank lines are ignored. `EXIT` / `QUIT` / EOF terminate with exit code 0.
Every invalid input prints exactly one `ERR <CODE>` line and never aborts the loop.

## Bounds

| symbol | value |
|---|---|
| depth | 1..12 |
| gold | 0..1000 |
| room slot | 1..depth |
| kind | `TRAP` \| `PUZZLE` \| `MONSTER` |
| threat | 0..100 |
| reward | 0..100 |
| party power | 0..1000 |
| journal depth | 32 entries per dungeon |

`id` is 1..16 characters from `[A-Za-z0-9_-]`.

## Commands

### `INIT <id> <depth> <gold>`
Registers a dungeon blueprint with `depth` room slots and a `gold` reserve.
Errors: `ARGS`, `BAD_ID`, `TYPE`, `RANGE`, `EXISTS`.

### `PLACE <id> <room> <kind> <threat> <reward>`
Puts an encounter into slot `room` (overwrite allowed). Snapshots state.
Errors: `ARGS`, `BAD_ID`, `TYPE`, `NO_DUNGEON`, `BAD_KIND`, `BAD_ROOM`, `RANGE`.

### `DELVE <id> <power>`
Walks rooms 1..depth in order, skipping empty slots.
For each filled room compute `eff`:

* `TRAP` -> `threat + 10`
* `PUZZLE` -> `max(0, threat - 5)`
* `MONSTER` -> `threat + 5`

If `power < eff` the run is `DEFEAT` and stops at that room.
Otherwise `power -= eff / 4` (integer floor), `cleared += 1`, `loot += reward`.

`score = cleared * 100 + loot / 2` on `DEFEAT`, else
`score = cleared * 100 + loot + gold / 10`.

Prints `RUN <id> <outcome> <cleared> <loot> <score>`.

### `UNDO <id>`
Pops the newest journal entry of that dungeon and restores its snapshot.
Prints `UNDO <id> <op> <seq>`. Errors: `NO_HISTORY`.

### `EVAL <id>`
`balance = threat_sum * 10000 / (threat_sum + reward_sum)` (0 when the sum is 0).
`risky` counts filled rooms with `threat >= 60` and `reward <= 100`.
Verdict: `balance < 3500` -> `REWARD_HEAVY`, `balance > 6500` -> `DANGER_HEAVY`,
else `BALANCED`.

Prints `EVAL <id> rooms=.. filled=.. threat_avg=.. reward_avg=.. balance=.. risky=.. verdict=..`.

### `QUERY <id> <mode>`
* `state` -> `STATE <id> depth=.. gold=.. runs=.. score=.. cleared=.. filled=..`
* `rooms` -> one `ROOM <slot> <kind> <threat> <reward>` per filled slot,
  `ROOM <slot> EMPTY` otherwise, slots ascending.
* `journal` -> `JOURNAL <id> entries=..` then `ENTRY <seq> <op>` oldest first.
* `top <k>` -> leaderboard of filled rooms sorted by `reward` desc, `threat` asc,
  `slot` asc, truncated to `k` (1..12). Header `TOP <id> k=<k> shown=<n>`,
  rows `RANK <rank> <slot> <kind> <threat> <reward>`.

Errors: `ARGS`, `BAD_ID`, `NO_DUNGEON`, `BAD_QUERY`, `TYPE`, `RANGE`.

### `STATS`
`STATS dungeons=<n> runs=<n> cleared=<n> best=<id|-> best_score=<s> mean=<m> median=<md>`
Aggregates over dungeons with at least one run; `best` breaks ties by smallest id,
`mean`/`median` are integer floor values (`0` when no run exists).

## Error codes
`ARGS`, `UNKNOWN_CMD`, `BAD_ID`, `TYPE`, `RANGE`, `EXISTS`, `NO_DUNGEON`,
`BAD_KIND`, `BAD_ROOM`, `BAD_QUERY`, `NO_HISTORY`.
