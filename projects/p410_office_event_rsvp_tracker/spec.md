# Office Event RSVP Tracker — Line Protocol Spec

All state is in-memory. Input is stdin, output is stdout, one record per line.
Blank lines are ignored. `QUIT` (or EOF) terminates with exit code 0.
Every malformed request prints `ERR <CODE>` and does not change state.

## Tokens
* IDs / names: 1..N chars from `[A-Za-z0-9_]` (id <= 16, event name <= 24, guest <= 12).
* Integers are plain decimal, no leading `+`, range checked per field.

## Commands
1. `EVENT <eid> <name> <capacity> <start>`
   capacity 1..500, start 0..1000000. Duplicate eid -> `ERR DUP_EVENT`.
   -> `OK EVENT <eid> <capacity> <start>`
2. `INVITE <eid> <guest> <tier>`
   tier 1..3. Missing event -> `ERR NO_EVENT`, duplicate guest -> `ERR DUP_GUEST`.
   -> `OK INVITE <eid> <guest> <tier>`
3. `RSVP <eid> <guest> <status> <party> <ts>`
   status in `YES|NO|MAYBE`; party 1..20; ts 0..1000000; guest must be invited.
   `NO` stores party 0. Any prior response is overwritten and undoable.
   -> `OK RSVP <eid> <guest> <status> <stored_party>`
4. `UNDO <n>` n 1..50: revert up to n most recent mutations (EVENT/INVITE/RSVP).
   -> `OK UNDO <actually_reverted>`
5. `LIST <eid> [status]` status in `YES|NO|MAYBE|PENDING`.
   -> `LIST <eid> <count>` then `<guest> <tier> <status> <party> <ts>` lines,
   guests sorted ascending by guest id; uninvited defaults `PENDING 0 -1`.
6. `RANK <eid> <k>` k 1..50: confirmed (YES) guests only, ordered by
   party desc, tier asc, guest id asc; `score = party*100 + (4-tier)*20`.
   -> `RANK <eid> <yes_total> <taken>` then `<pos> <guest> <party> <tier> <score>`.
7. `STATS <eid>`
   -> `STATS <eid> <invited> <yes> <no> <maybe> <pending> <headcount> <fill_bp> <mean_bp> <max_party> <overbook>`
   `headcount` = sum of YES party sizes, `fill_bp = headcount*10000/capacity` (floor),
   `mean_bp = headcount*100/yes` (floor, 0 when no YES), `overbook` is 1/0.
8. `CAL <from> <to>` window [from,to], from <= to, both 0..1000000.
   -> `CAL <count>` then `<eid> <start> <name> <capacity> <yes> <headcount>`
   sorted by start asc then eid asc.

## Error codes
`ERR ARITY`, `ERR BAD_ID`, `ERR BAD_NAME`, `ERR BAD_CAPACITY`, `ERR BAD_TIER`,
`ERR BAD_STATUS`, `ERR BAD_PARTY`, `ERR BAD_TIME`, `ERR BAD_RANGE`,
`ERR BAD_COUNT`, `ERR DUP_EVENT`, `ERR DUP_GUEST`, `ERR NO_EVENT`,
`ERR NO_GUEST`, `ERR FULL`, `ERR UNKNOWN_CMD`.

## Limits
MAX_EVENTS 100, MAX_GUESTS 300 per event, MAX_ACTIONS 1600 (oldest dropped).
