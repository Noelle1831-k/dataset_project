# Drift Rivals — Model-B specification

`Drift Rivals` is a deterministic stdin/stdout drift-competition manager. Blank
lines are ignored and `EXIT` or `QUIT` terminates with status `0`. Every invalid
line prints one `ERR <CODE>` line and leaves the competition available for the
next command. Valid commands use `COMMAND key=value ...` syntax.

## Domain

A rival has an identifier (1–16 letters, digits, `_`, `-`), a car from
`AE86|S15|RX7|GT86|SUPRA`, engine power 1–600, chassis control 1–100, plus
aggregate run statistics. Scores are exact non-negative integers:

`score = points * (100 + combo + control // 10 + (20 when clean else 0)) // 100`

Points are 0–10000, combo 0–200, and clean is 0/1.

## Commands

- `REGISTER id=<id> car=<car> power=<int> control=<int>` creates a rival.
- `RUN id=<id> points=<int> combo=<int> clean=<0|1>` records a scored run.
- `UPDATE id=<id> field=<power|control> value=<int>` changes one setup value.
- `REMOVE id=<id>` removes a rival.
- `ROLLBACK n=<int>` restores the registry before the last `n` successful
  mutations; rollback is itself non-journaled.
- `LEADERBOARD [top=<1..100>] [car=<car>] [min=<int>]` ranks scored rivals by
  total score, then best score, then identifier; default top is 10.
- `STATS` reports rival/run totals and integer mean, median, p90, and outlier
  counts over per-rival total scores.

Successful mutations print `OK ...`; leaderboard prints a `BOARD` header plus
`RANK` rows; statistics print one `STATS` line. All arithmetic uses floor
division on non-negative integers.
