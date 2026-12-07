# Office Space Utilizer

Line protocol over stdin/stdout. Blank lines are ignored. `EXIT` and `QUIT` stop with exit code 0.
All numbers are integers. Utilization is `occupied * 10000 // seats`, floored.

## Commands
- `REGISTER <id> <zone> <seats> <occupied>`: add a workspace. `1 <= seats <= 1000`, `0 <= occupied <= seats`.
- `UPDATE <id> <field>=<value> [...]`: atomically change `zone`, `seats`, or `occupied`.
- `REMOVE <id>`: delete a workspace.
- `ROLLBACK [n]`: undo the last `n` mutations (default 1).
- `FILTER [zone=Z] [min_util=N] [max_util=N] [min_seats=N] [max_seats=N]`: list matching workspaces, sorted by id.
- `REPORT`: aggregate seats, occupancy, mean/median/p90 utilization, and alert counts.
- `LEADERBOARD [k]`: top k (default 3) by utilization desc, occupied desc, id asc.
- `EXIT` / `QUIT`: terminate.

## Errors
`ERR CODE` on one line, always with process exit code 0. Codes: `SYNTAX`, `BAD_ID`, `BAD_INT`,
`BAD_FIELD`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`, `ROLLBACK_RANGE`, `UNKNOWN_COMMAND`.

## Canonical output
Records render as `WS id=<id> zone=<z> seats=<n> occupied=<n> utilization_bps=<bps>`.
Successful mutations start with `OK`. Query headers use `OK <CMD> count=<n>`.
