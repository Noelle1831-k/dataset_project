# BreachAlert Line Protocol

All input is read from stdin, one command per line. Blank lines are ignored.
EOF or `QUIT` exits with status 0.

## State
Each incident: `id` (1..1000000), `sev` (1..5), `risk` (0..10000 basis points),
`asset` (1..32 chars of letters/digits/underscore/hyphen), `state` in
`OPEN|TRIAGED|CLOSED`. At most 4000 live incidents. History window is 512
mutations (oldest entry is dropped when the window is full).

## Commands
- `ADD <id> <sev> <risk> <asset> <state>` -> `OK ADD <id>`
- `UPDATE <id> <sev> <risk> <state>` -> `OK UPDATE <id>`
- `DEL <id>` -> `OK DEL <id>`
- `QUERY <state|*|ANY> <minRisk>` -> `OK <n>` then one `ROW <id> <sev> <risk> <asset> <state>`
  per incident ordered by ascending id.
- `SCAN <assetPrefix> <minRisk>` -> `OK <n>` then `ROW ...` ordered by risk
  descending, then id ascending.
- `TOP <k>` (k >= 0) -> `OK <n>` then `RANK <pos> <id> <sev> <risk>` ordered by
  risk descending, severity descending, id ascending; n = min(k, live count).
- `STATS` -> `OK <count> <totalRisk> <meanRisk> <medianRisk> <maxRisk> <open> <triaged> <closed>`.
  Mean is floor(total/count); median is the middle value or floor average of the
  two middle values; empty ledger prints all zeros.
- `ALERTS` -> `OK <n>` then `ALERT <id> <risk> <asset>` for OPEN incidents with
  risk >= 9000, ordered by risk descending then id ascending.
- `UNDO` -> `OK UNDO <remaining>` restoring the ledger state before the most
  recent mutation; `ERR HISTORY` when empty.

## Errors
`ERR SYNTAX` unknown command or wrong arity, `ERR ARG` malformed token,
`ERR RANGE` numeric out of bounds, `ERR DUP` duplicate id, `ERR NOTFOUND`
unknown id, `ERR FULL` capacity reached, `ERR HISTORY` empty undo stack.
Errors print one line and never terminate the session.
