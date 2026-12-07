# SportMatch Predictor — Model-B specification

Pure `stdin -> stdout` line protocol. Every command is one line of whitespace-separated
tokens. Blank lines are ignored. `EXIT`, `QUIT` or EOF terminate with status `0`.
All arithmetic is exact integer arithmetic on basis points (`0..10000`).
Invalid input never crashes: it prints one `ERR <CODE>` line and the loop continues.

## Tokens

- `match_id`: `[A-Za-z0-9_-]{1,32}` (case-sensitive)
- `sport`: one of `SOCCER`, `BASKETBALL`, `TENNIS`, `HOCKEY`, `BASEBALL` (input is up-cased)
- `team`: `[A-Za-z0-9_.-]{1,24}` (case preserved)
- integers: optional leading `-`, digits only, at most 9 digits

## Commands

| Command | Success output |
|---|---|
| `REGISTER <id> <sport> <home> <away>` | `OK REGISTER <id>` |
| `FEATURE <id> <form_home> <form_away> <advantage> <h2h>` | `OK FEATURE <id>` |
| `PREDICT <id>` | `PREDICT <id> HOME=<bp> DRAW=<bp> AWAY=<bp> PICK=<HOME\|DRAW\|AWAY> CONF=<bp>` |
| `RESULT <id> <home_goals> <away_goals>` | `RESULT <id> OUTCOME=<...> SCORE=<0..10000> HIT=<0\|1>` |
| `REPORT <id>` | 5 lines: `REPORT <id>`, `SPORT=.. HOME=.. AWAY=.. STATUS=..`, `FORM_HOME=.. FORM_AWAY=.. ADVANTAGE=.. H2H=..`, `PROB HOME=.. DRAW=.. AWAY=..` (or `PROB PENDING`), `PICK=.. CONF=..` (or `PICK=NONE CONF=0`) |
| `FILTER <sport> <min_home_bp>` | `FILTER <sport> <min> COUNT=<n>` then `<id> <p_home>` per row |
| `LEADERBOARD <k>` | `LEADERBOARD <k>` then `<rank> <id> <score> <hit>` per resolved row |
| `ROLLBACK <n>` | `OK ROLLBACK <n> RESTORED=<match_count>` |
| `STATS` | 4 lines: counts, `MEAN_HOME/MEDIAN_HOME/P90_HOME`, `HITS/HIT_RATE/MEAN_SCORE`, `BEST=<id\|NONE>` |

### Ranges

`form_home`, `form_away`, `h2h` in `0..1000`; `advantage` in `0..500`;
goals in `0..99`; `min_home_bp` in `0..10000`; `k` in `1..1000`.

### Prediction model

```
S_HOME = form_home*2 + advantage + h2h
S_AWAY = form_away*2 + (1000 - h2h)
TOTAL  = S_HOME + S_AWAY + 1200          # 1200 = draw weight, always positive
p_home = S_HOME * 10000 // TOTAL
p_away = S_AWAY * 10000 // TOTAL
p_draw = 10000 - p_home - p_away
PICK   = first maximum in the order HOME, DRAW, AWAY (strict `>` replacement)
CONF   = the winning probability
```

### Resolution scoring

Outcome from goals: more home goals `HOME`, equal `DRAW`, fewer `AWAY`.
`distance = |p_home-a_home| + |p_draw-a_draw| + |p_away-a_away|` with the actual
outcome vector at `10000`; `SCORE = 10000 - distance // 2` (always `0..10000`).
`HIT = 1` when `PICK` equals the actual outcome.

### Journal / rollback

`REGISTER`, `FEATURE`, `PREDICT` and `RESULT` are mutations. Each mutation appends
a full snapshot of the registry to the journal (baseline snapshot index `0`).
`ROLLBACK n` restores the snapshot `n` steps back; if fewer than `n` mutations
are recorded it prints `ERR NO_HISTORY`. Journal keeps at most 200 snapshots (the
baseline is always preserved).

### Sorting

`FILTER` rows: `p_home` descending, then `match_id` ascending (byte order).
`LEADERBOARD` rows: `SCORE` descending, then `match_id` ascending; only resolved
matches. `STATS` median is the middle value or `(a+b)//2` for an even count;
`p90` index is `(n*90)//100` clamped to `n-1`.

## Error codes

`ERR SYNTAX`, `ERR BAD_NUMBER`, `ERR UNKNOWN_SPORT`, `ERR DUPLICATE_ID`,
`ERR NOT_FOUND`, `ERR NOT_PREDICTED`, `ERR ALREADY_RESOLVED`, `ERR NO_HISTORY`,
`ERR UNKNOWN_COMMAND`. All exit code `0`.
