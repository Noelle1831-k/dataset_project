# SecurityShield line protocol

The engine reads whitespace-tokenized commands from stdin and writes one response block per
command. Blank lines are ignored. `EXIT` and `QUIT` finish with status 0; EOF also finishes 0.

## Input model
A device has `id` (1..16 chars from `a-z`, `0-9`, `_`, `-`), `kind` (camera, sensor,
gateway, hub, thermostat), integer `score` (0..1000), `status` (active, quarantined,
offline), cumulative `risk`, and cumulative `scans`. New devices begin active with zero
risk/scans. Numeric fields are plain base-10 non-negative integers; signs are invalid.

## Commands
- `REGISTER id kind score` -> `OK REGISTER id=<id> kind=<kind> score=<score> status=active`
- `UPDATE id score status` -> `OK UPDATE id=<id> score=<score> status=<status>`
- `REMOVE id` -> `OK REMOVE id=<id> remaining=<count>`
- `SCAN id severity` (severity 1..5): adds `severity*10` risk, increments scans, and
  auto-quarantines an active device when risk reaches 60.
  `OK SCAN id=<id> severity=<n> risk=<n> status=<status> alert=<0|1>`
- `FILTER [class=K] [status=S] [min=N] [max=N] [sort=id|score|risk]
  [order=asc|desc] [limit=N]` defaults to `sort=id order=asc limit=10`.
  Prints `OK FILTER count=<matched>` then at most `limit` rows:
  `DEV id=<id> kind=<kind> score=<score> status=<status> risk=<risk> scans=<scans>`.
  Sort ties always use id ascending. `min > max` is `ERR BAD_FILTER`.
- `ROLLBACK steps` restores the registry to the state before each of the last `steps`
  successful mutations. Steps must not exceed history; otherwise `ERR EMPTY`.
  `OK ROLLBACK steps=<n> remaining=<history> devices=<count>`
- `REPORT` or `REPORT mode=summary`: `OK REPORT count=<n> active=<n> quarantined=<n>
  offline=<n> avg=<n> median=<n> p90=<n> risk=<n>` (integer floor statistics).
- `REPORT mode=leaderboard [top=N]` defaults `top=5`, rank order is risk descending,
  score descending, then id ascending. Prints `OK REPORT count=<shown> mode=leaderboard`
  followed by `RANK pos=<n> id=<id> score=<n> risk=<n> status=<s>`.
- `EXIT` / `QUIT`: no output, exit 0.

## Errors
Every invalid command prints exactly one `ERR <CODE>` line and the engine continues.
Codes: `SYNTAX`, `BAD_ARG`, `BAD_ID`, `BAD_KIND`, `BAD_SCORE`, `BAD_STATUS`,
`BAD_SEVERITY`, `BAD_FILTER`, `BAD_OPTION`, `EXISTS`, `NOT_FOUND`, `EMPTY`,
`UNKNOWN_COMMAND`.
Invalid commands never change state or history. Arithmetic uses non-negative integers only;
mean is floor(sum/count), median is the lower-middle value for odd counts and the floor
average of the two middle values for even counts, and p90 is the sorted value at index
`((count-1)*90)/100` (integer floor).
