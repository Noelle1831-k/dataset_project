# Board Game Challenge Creator — Model B

Deterministic, integer-only `stdin`/`stdout` line protocol for authoring and
ranking board-game challenge scenarios. No UI, no clock, no randomness, no
external files. Every invalid input prints one `ERR <CODE>` line and leaves the
process alive with exit code `0`. Blank lines are ignored; `EXIT`, `QUIT` and
EOF terminate with exit code `0`.

## Domain

A challenge (`id`) has a `board`, `players`, `difficulty`, `resources` and up to
eight named missions. Boards: `ISLAND`, `DUNGEON`, `TRADE`, `SIEGE`, `RACE`.
Mission kinds: `SURVIVE`, `COLLECT`, `CONQUER`, `ESCORT`, `DEFEND`.

Canonical id: `[a-z][a-z0-9_]{0,15}`. Mission name: `[a-z][a-z0-9_]{0,11}`.
Fields are strict; unknown, duplicate or missing `key=value` tokens are errors.

## Commands

| Command | Form | Result |
| --- | --- | --- |
| `CREATE` | `CREATE id=<id> board=<B> players=<2..6> difficulty=<1..5> resources=<0..9999>` | `OK CREATE id=<id> score=<n> tier=<T>` |
| `CONFIG` | `CONFIG id=<id> key=<players\|difficulty\|resources\|board> value=<v>` | `OK CONFIG id=<id> rev=<n>` |
| `MISSION` | `MISSION id=<id> name=<token> target=<1..99> [type=<K>]` | `OK MISSION id=<id> missions=<m> targets=<sum>` |
| `SCORE` | `SCORE id=<id>` | `OK SCORE id=<id> score=<n> tier=<T> alerts=<A,NONE>` |
| `FILTER` | `FILTER field=<f> op=<lt\|lte\|gt\|gte\|eq> value=<n> [board=<B>] [sort=<f>] [limit=<1..50>]` | `OK FILTER count=<n>` + `ROW ...` lines |
| `LEADERBOARD` | `LEADERBOARD k=<1..10> [board=<B>]` | `OK LEADERBOARD count=<n>`, `RANK ...`, `SUMMARY ...` |
| `ROLLBACK` | `ROLLBACK n=<1..200>` | `OK ROLLBACK restored=<n> rev=<n>` |

Every `CREATE`, `CONFIG`, `MISSION` first records a full registry snapshot in
the journal (depth 200, oldest discarded). `ROLLBACK` restores the snapshot
`n` mutations back; no history is `ERR EMPTY`, over-deep is `ERR RANGE`.

## Integer scoring

With `targets` = sum of mission targets and `need = players * 50`:

```
fit       = 50                         when resources >= need
          = resources * 50 // need     otherwise
balance   = 40 - abs(players - 4) * 10
base      = 100
challenge = difficulty * 25
mission   = min(targets, 300)
score     = base + balance + challenge + mission + fit
```

Tiers: `ELITE >= 480`, `STRONG >= 380`, `BALANCED >= 280`, `FRAGILE >= 180`,
otherwise `BROKEN`. Alerts are emitted in this fixed order, joined by commas:
`OVERCROWDED` (players == 6 and resources < 300), `BRUTAL` (difficulty == 5 and
players <= 2), `STARVED` (resources < need and missions >= 3), `TRIVIAL`
(difficulty <= 1 and targets < 20). No alert renders as `NONE`.

## Ordering and statistics

`FILTER` sorts by `score` descending (default), or the chosen field descending;
`id` is always the final ascending tie-break. `LEADERBOARD` ranks by score
descending, mission count descending, targets descending, then id ascending.
`SUMMARY` uses floor integer statistics: `mean`, `median`, `max`, and `p90`
at index `((n - 1) * 90) // 100` of the ascending score list.

## Error codes

`SYNTAX`, `ARG`, `RANGE`, `UNKNOWN_CMD`, `NOT_FOUND`, `DUPLICATE`, `LIMIT`,
`EMPTY`.
