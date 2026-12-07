# Quest Difficulty Analyzer (Model-B)

A deterministic, line-oriented quest analysis engine. Every command reads one line from
standard input and emits one or more result lines. Blank lines are ignored. An `EXIT`
or `QUIT` line, or end of file, terminates the program with status code zero.

## Entity

A quest is identified by a lowercase alphanumeric id of at most 12 characters. Its
parameters are:

- `base`  readiness level, integer 1..100
- `enemy` encounter strength, integer 0..1000
- `skills` required skill count, integer 0..10
- `minutes` allowed preparation time, integer 1..1440
- `risk` hazard basis, integer 0..100

The difficulty score is exact integer arithmetic:

```
urgency = max(0, 720 - minutes) * 2
score   = base * 10 + enemy * 3 + skills * 90 + risk * 2 + urgency
```

Tiers are `EASY` (`score < 1500`), `MODERATE` (`< 3000`), `HARD` (`< 4500`),
`SEVERE` (`< 6000`) and `LEGENDARY` (all remaining scores). Advice is `READY` below
3000, `PREPARE` below 5000 and `DEFER` otherwise. An alert is any score >= 4500.

## Commands

- `REGISTER id base enemy skills minutes risk` creates a quest; duplicate ids fail.
- `UPDATE id enemy skills minutes` replaces the three dynamic parameters.
- `REMOVE id` deletes a quest and records the removal for undo.
- `EVAL id` prints `EVAL id score=N tier=T advice=A`.
- `LEADERBOARD k` prints a header plus the top k quests ordered by score descending,
  then id ascending. `k` must be 1..100.
- `REPORT` prints aggregate count, integer mean/median/min/max/p90, alert and outlier
  counts, then tier totals in canonical order.
- `ROLLBACK n` undoes the last n successful mutations and prints the undone and quest
  counts. `n` must be 1..64 and cannot exceed the available history.
- `EXIT` stops the engine; `QUIT` is accepted as an alias.

Successful mutations print `OK <COMMAND> id=<id> total=<quest-count>` (registration
and update), `OK REMOVE id=<id> total=<n>`, or `OK ROLLBACK undone=<n> quests=<n>`.
Errors print `ERR <CODE>` and never terminate the process. Codes are `SYNTAX`,
`ARG`, `ID`, `DUPLICATE`, `NOT_FOUND`, `NO_HISTORY` and `UNKNOWN`.

Outliers are scores strictly greater than twice the integer mean; p90 uses the
nearest-rank rule `max(1, ceil(0.9 * count))`.
