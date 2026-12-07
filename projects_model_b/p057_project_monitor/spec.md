# Project Monitor (Model B)

A deterministic management-game monitor. Projects are tracked in integer cents and
basis points (bp, 0..10000). Every successful mutation is journaled for LIFO rollback.

## Protocol
Blank lines are ignored; `EXIT` or `QUIT` leaves with status 0. Commands are
case-insensitive; ids are case-sensitive. Errors print one `ERR <CODE>` line and
never stop the loop.

- `REGISTER <id> <budget> <deadline>` budget 1..1e12 cents, deadline 0..100000
- `UPDATE <id> <progress_delta> <spend_delta>` progress delta -10000..10000,
  spend delta -1e12..1e12; progress clamps to 0..10000, spend floors at 0.
- `REMOVE <id>`
- `ROLLBACK <steps>` undo the last N successful mutations.
- `FILTER [status=healthy|watch|critical|done] [min_progress=N] [max_spend=N]
  [sort=id|progress|spend|risk] [desc=0|1] [top=N]`
- `LEADERBOARD <progress|spend|risk> <top>`
- `REPORT`

Risk = deficit/2 + min(5000, overspend_bp/2) + deadline pressure (2500/1200/500
for deadlines <=10/<=30/<=90), capped at 2500 for completed work, then 0..10000.
Status: done at 10000 progress; critical risk>=7000; watch risk>=3500; else healthy.
All divisions are non-negative integer floor divisions.
