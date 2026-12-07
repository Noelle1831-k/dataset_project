# Board Game Score Predictor — CLI Contract

Pure `stdin` -> `stdout` line protocol. Blank lines are ignored. `QUIT` or `EOF`
terminates with exit code `0`. Invalid input prints one `ERR <CODE>` line and the
engine keeps running. All arithmetic is exact integer arithmetic; no clocks, no
randomness, no file or network I/O.

## Model

For a player `p` and game type `t`:

```
weighted = (p.skill * 3 + p.form * 2 + p.exp * 1) // 10
bias     = clamp(trunc_div(p.residual, p.games), -100, 100)   # 0 when games == 0
pred     = game_base(t) + weighted + strategy_bonus(p.strategy)
pred     = clamp(pred + bias - 20 * (count - 2), 0, 1000)     # count >= 1
```

`trunc_div(a, b)` divides `b > 0` with truncation toward zero. Bases:
`ARENA=500`, `RACE=450`, `PUZZLE=400`, `COOP=350`. Strategy bonuses:
`AGGR=40`, `BALA=20`, `DEFE=10`, `ADPT=30`.

`RECORD` accumulates `residual += actual - pred(p, t, 1)` and `games += 1`,
so the predictor adapts toward observed results.

## Commands

| Command | Arguments | Success output |
|---|---|---|
| `INIT` | `<capacity 1..1000>` | `OK INIT <capacity>` |
| `ADD` | `<pid 1..1000000> <name 1..24 alnum/_> <skill 0..1000> <form 0..1000> <exp 0..1000> <strategy>` | `OK ADD <pid> <name>` |
| `RECORD` | `<pid> <game_type> <actual 0..1000>` | `OK RECORD <pid> <actual> <games> bias=<bias>` |
| `PREDICT` | `<game_type> <count> <pid...count>` | `RANK <r> <pid> <name> <score>` lines then `PREDICT count=<n> type=<t>` |
| `FIND` | `<minSkill> <maxSkill>` | `PLAYER <pid> <name> <skill> <form> <exp> <strategy> <games>` lines then `FIND count=<k>` |
| `STATS` | none | `STATS players=<n> games=<g> avg_skill=<a> median_skill=<m> avg_actual=<aa> best=<pid> outlier=<pid>` |
| `UNDO` | none | `OK UNDO ADD <pid>` or `OK UNDO RECORD <pid>` |

`INIT` resets the roster, the counters and the undo stack, and must precede all
other state commands. `PREDICT` ranks by score descending then pid ascending;
`FIND` lists by pid ascending with an inclusive skill range; ties everywhere are
broken by the smaller pid. `STATS` uses `median` = middle value for odd counts and
`(left + right) // 2` for even counts; `best` = highest `ARENA` prediction at
`count = players` (0 when empty), `outlier` = largest `abs(bias)` (0 when empty).

## Errors

`ERR BAD_ARGS` (arity/count/duplicate pid), `ERR UNKNOWN_CMD`, `ERR NO_INIT`,
`ERR DUP_ID`, `ERR NO_PLAYER`, `ERR CAPACITY`, `ERR BAD_NUM`, `ERR BAD_TYPE`
(unknown game type or player strategy), `ERR BAD_NAME`, `ERR EMPTY_HISTORY`.

## Engine limits and invariants

Capacity bounds roster size; undo replays the inverse of the last `ADD`/`RECORD`
only; scores are clamped to `0..1000` and bias to `-100..100`; output is fully
deterministic for identical input.
