# SportsShotTracker — Model-B line protocol spec

Pure `stdin` -> `stdout` engine. One command per line, `key=value` tokens in any
order after the command word. Blank lines are ignored. `EXIT`, `QUIT` or `EOF`
terminate with status `0`. Every failure prints a single `ERR <CODE>` line and
still exits `0`. All arithmetic is exact integer arithmetic; no floats are used.

## Vocabulary

- athlete id / shot id: `[A-Za-z0-9_.-]`, length 1..24 (shot id is a positive int, 1..1000000)
- sport: `basketball | hockey | soccer`
- shot type: `two | three | free | lateral | penalty`
- outcome: `made | missed`
- dist: integer centimetres, `0..9999`
- zone index: `min(dist / 150, 4)` -> `rim, short, mid, long, deep`

## Commands

| Command | Tokens | Success line |
|---|---|---|
| `REGISTER` | `id name sport` | `OK REGISTER id=<id> name=<name> sport=<sport>` |
| `LOG` | `shot athlete type dist outcome` | `OK LOG shot=<shot> athlete=<id> dist=<d> outcome=<o>` |
| `UPDATE` | `shot` + at least one of `dist outcome` | `OK UPDATE shot=<shot> dist=<d> outcome=<o>` |
| `REMOVE` | `shot` | `OK REMOVE shot=<shot> athlete=<id>` |
| `ROLLBACK` | `steps` (1..64, <= journal depth) | `OK ROLLBACK steps=<n> shots=<count> athletes=<count>` |
| `REPORT` | `athlete` + optional `type outcome min_dist max_dist` | single `REPORT ...` line |
| `LEADERBOARD` | `metric=acc|made|volume`, `top` (default 3, 1..50), optional `sport` | header + `RANK ...` lines |

### REPORT line

```
REPORT athlete=<id> sport=<sport> attempts=<n> made=<m> missed=<k> acc_bps=<bps> avg=<a> median=<med> p90=<p90> hot=<zone> alert=<code>
```

- `acc_bps = made * 10000 / attempts` (floor); `0` attempts yields `0` and `hot=none`.
- `avg = sum(dist) / attempts` (floor); `median` = lower median; `p90` = nearest-rank
  index `((attempts - 1) * 90) / 100`.
- `hot` = zone with most made shots, ties resolved by lowest zone index.
- `alert`: `none` when attempts `< 5`; `HOT_STREAK` when the last 3 logged shots of
  the athlete are made and `acc_bps >= 4000`; else `COLD` when `acc_bps < 3500`; else `none`.

### LEADERBOARD

`metric=acc` sorts by `acc_bps` desc, then `made` desc, then id asc. `metric=made`
sorts by `made` desc, then id asc. `metric=volume` sorts by `attempts` desc, then id
asc. Optional `sport` restricts the pool; only athletes with >= 1 shot qualify.

## Error codes

`ERR BAD_SYNTAX`, `ERR BAD_ARG`, `ERR UNKNOWN_CMD`, `ERR DUP_ID`, `ERR DUP_SHOT`,
`ERR NO_ATHLETE`, `ERR NO_SHOT`, `ERR RANGE`, `ERR ROLLBACK_EMPTY`,
`ERR ROLLBACK_RANGE`. Inputs are never fatal: recovery commands on later lines are
processed normally.

## Journal

Every mutation (`REGISTER`, `LOG`, `UPDATE`, `REMOVE`) records a pre-state snapshot
(capped at 64 entries, oldest dropped first). `ROLLBACK steps=n` restores the
snapshot taken before the n-th most recent mutation and discards those n entries.
