# Board Game Timer Assistant (Model B)

Deterministic stdin -> stdout engine for board-game phase timers. Seconds are
integers; every arithmetic step is exact and no clock or randomness is used.

## Commands

- `REGISTER id phase turns budget alert` - create a timer. `turns` 1..99,
  `budget` 1..86400, `alert` 1..budget, phase/id ASCII `[A-Za-z0-9_-]`.
- `TICK id sec` - consume 1..86400 seconds. Full turns roll over; an alert
  line fires once per turn when remaining seconds reach the threshold.
- `HOLD id` / `RESUME id` - pause and unpause an active timer.
- `NEXT id` - end the current turn manually.
- `ROLLBACK n` - replay-journal undo of the last `n` mutating commands.
- `FILTER [phase=] [state=] [alert=yes|no]` - indexed predicate scan.
- `RANK [k=] [phase=]` - remaining-time leaderboard, k 1..50.
- `REPORT id` / `STATS` - detail record and integer statistical rollup.
- `EXIT` / `QUIT` - clean stop (exit code 0).

## Output

`OK ...`, `ALERT ...`, `REPORT ...`, or `ERR <CODE> <detail>`. Errors never
terminate the loop. Blank lines and `#` comments are ignored.
