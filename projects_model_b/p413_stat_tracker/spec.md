# Stat Tracker (Model B)

Pure stdin -> stdout line protocol. Each non-empty line is `COMMAND key=value ...`.
`EXIT`, `QUIT` stop with exit 0; blank lines are ignored. Successful commands
start with `OK`; all invalid input prints exactly `ERR CODE` (or `ERR CODE detail=value`)
and keeps the process alive.

## Domain
Players have immutable `id` and `sport`, plus mutable `name` and `role`.
Stats `goals`, `assists`, `saves` are non-negative integers capped at 1,000,000.
`score = goals*5 + assists*3 + saves*2`, using exact integer arithmetic only.
Sports: soccer, basketball, hockey. Roles: forward, guard, goalie, midfielder,
center, winger. IDs and names use `[A-Za-z0-9_-]` only (1..16 / 1..24 chars).

## Commands
* `REGISTER id=... name=... sport=... role=...` -- create zeroed player.
* `UPDATE id=... [name=...] [role=...]` -- mutate profile, at least one field.
* `RECORD id=... [goals=N] [assists=N] [saves=N]` -- increment stats, at least one
  non-zero delta; totals must stay <= 1,000,000.
* `REMOVE id=...` -- delete player.
* `ROLLBACK [steps=N]` -- undo the last N successful mutations (default 1).
* `FILTER [sport=...] [role=...] [min_score=N] [max_score=N] [sort=...]
  [order=asc|desc] [limit=N]` -- default `sort=score order=desc limit=100`.
  Sorts by chosen key then id ascending; prints `PLAYER` rows and `SUMMARY`.
* `LEADERBOARD [sport=...] [metric=score|goals|assists|saves] [limit=N]`
  -- descending metric, id-ascending ties, default limit 5; prints `RANK` rows.
* `EXIT` / `QUIT` -- terminate.

## Canonical output
`REGISTER`/`UPDATE`/`RECORD`/`REMOVE` print one `OK CMD ...` status line.
`ROLLBACK` prints `OK ROLLBACK steps=N seq=S players=P`.
`FILTER` prints a count line, zero or more player rows, then a summary line.
`LEADERBOARD` prints a count line, rank rows, then a summary line.
Summary fields: `count goals assists saves mean_score median_score p90_score outliers`.
Mean and median use non-negative integer floor division; p90 uses nearest-rank.
