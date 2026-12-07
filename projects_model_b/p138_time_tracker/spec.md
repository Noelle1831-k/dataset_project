# Time Tracker -- Model B CLI

All state is in memory. Input is one command per line; blank lines are ignored.
`EOF`, `EXIT`, and `QUIT` terminate with exit code 0. Errors print one
`ERR <CODE>` line and never alter state. Integer units are minutes.

## Commands

- `REGISTER <id> <name> <category> <budget> <alert_at>`
  Creates a task. `id` is unique (1..16 safe chars), `name` 1..24 safe chars,
  `category` 1..16 safe chars. `budget` is 1..1,000,000; `alert_at` is
  0..budget. `ALL` is reserved. Reply: `OK REGISTER <id>`.
- `START <id> <minute>` -- begins a timer at a non-negative absolute minute.
  Reply: `OK START <id> <minute>`. A running task cannot be started twice.
- `STOP <id> <minute>` -- stops a running timer. The stop minute must not
  precede the start. Reply: `OK STOP <id> <elapsed> <actual>`.
- `REMOVE <id>` -- deletes a task and its active timer. Reply: `OK REMOVE <id>`.
- `ROLLBACK <n>` -- restores the state before the last `n` state changes,
  consuming those journal entries. The applied count is clamped to history.
  Reply: `OK ROLLBACK <requested> <applied>`.
- `REPORT <id>|ALL` -- reports one task, or an integer summary of all tasks.
  Replies:
  `REPORT <id> <name> <category> <budget> <actual> <util_bp> <sessions>
  <alert_at> <status> <alert>` and
  `SUMMARY <count> <total_actual> <total_budget> <avg> <median> <p90> <alerts>`.
- `LEADERBOARD <ALL|category> <k>` -- filters by category and ranks by
  actual time descending, sessions descending, then id ascending. Reply:
  `LEADERBOARD <selector> <shown>` followed by
  `RANK <pos> <id> <actual> <util_bp> <sessions> <alert>`.

`util_bp` is exact non-negative floor division `actual * 10000 / budget`.
`status` is `RUNNING` while active, else `ALERT` when `actual >= alert_at`,
else `READY`. `alert` is `1` when the threshold is reached, otherwise `0`.
Tie-breaking, floor arithmetic, and all formatting are deterministic.
