# FriendMatch line protocol

All input is UTF-8 text on stdin, one command per line. Blank lines are ignored.
`EOF`, `EXIT`, and `QUIT` terminate with status 0. Every malformed request prints
one `ERR <CODE>` line and does not terminate the process. IDs are case-sensitive;
cities and interests are canonicalized to lower case. Duplicate interests are
rejected. Age is an integer in `18..99`; profile IDs contain 2..12 ASCII letters,
digits, or `_`; city/interest tokens contain 2..12 ASCII letters, digits, or `-`.

## Commands

- `REGISTER <id> <age> <city> <interests>` creates an active profile.
  Interests are a comma-separated list of 1..8 unique tokens. Success:
  `OK REGISTER <id>`. Duplicate id: `ERR DUPLICATE`.
- `UPDATE <id> <age> <city> <interests>` replaces those three fields, preserving
  status. Success: `OK UPDATE <id>`. Unknown id: `ERR NOT_FOUND`.
- `REMOVE <id>` removes an active profile. Success: `OK REMOVE <id>`.
- `MATCH <id> <k>` ranks up to `k` (1..10) other profiles by compatibility.
  The integer score is `interest_bp*60/100 + max(0,3000-150*age_gap) + 1000`
  where the last term applies only to an equal city; `interest_bp` is
  `10000*shared/union`, using non-negative floor division. Order is score desc,
  shared desc, id asc. Output `MATCH <count>` then
  `RANK <rank> <id> <score> <shared>`.
- `FILTER <min_age> <max_age> <city|any> <interest|any>` selects active profiles
  inside the inclusive age range and optional exact city/interest. Order is age
  asc, then id asc. Output `FILTER <count>` then
  `PROFILE <id> <age> <city> <interest_count>`.
- `ROLLBACK <steps>` reverses that many mutating journal entries, newest first.
  `steps` is 0..100. If it exceeds the journal depth, nothing changes and output
  is `ERR EMPTY`. Success: `ROLLBACK <applied> <remaining>`.
- `REPORT` has no arguments and prints `PROFILES <n>`, `ACTIVE <n>`,
  `MEAN_AGE <floor mean>`, `MEDIAN_AGE <lower median>`, `CITIES <distinct>`,
  and `TOP_INTERESTS <token>:<count>,...` (up to three, count desc then token
  asc) or `TOP_INTERESTS NONE`.

## Error codes

`ERR BAD_ARG`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR EMPTY`, and
`ERR UNKNOWN`. All errors exit 0 and leave state unchanged.
