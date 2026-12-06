# Travel Navigator — line protocol spec

Input is read line by line from stdin. Blank lines are ignored. `EOF` or `QUIT`
exit with status 0. Every command prints exactly one line. Invalid input prints
`ERR <CODE>` and keeps the process alive.

Places: `id` 1..1000000, `name` 1..16 chars (no spaces), category in
`city|landmark|food|park|transit|hotel`, landmark flag 0/1, contact 0..999999999.
Routes are undirected: `from to minutes mode`, minutes 1..100000, mode in
`walk|bus|train|ferry`. Route ids are assigned in insertion order.

## Commands

- `ADDPLACE <id> <name> <category>` -> `OK ADDPLACE <id>`
- `ADDROUTE <from> <to> <minutes> <mode>` -> `OK ADDROUTE <from> <to> <minutes>`
- `DELPLACE <id>` -> `OK DELPLACE <id> <removedRoutes>`
- `MARK <id> <0|1>` -> `OK MARK <id> <0|1>`
- `CONTACT <id> <phone>` -> `OK CONTACT <id> <phone>`
- `ROUTE <from> <to>` -> `ROUTE <minutes> <hops> <id>...` (deterministic
  Dijkstra: smallest time, then fewest hops, then smallest predecessor id)
- `NEARBY <id> <k>` -> `NEARBY <count> <id>:<dist> ...` (dist asc, id asc)
- `RANK <k>` -> `RANK <count> <id>:<reachable> ...`
  (reachable desc, landmark desc, degree desc, id asc)
- `STATS` -> `STATS places=<p> routes=<r> landmarks=<l> contacts=<c> components=<k> avgmin=<m>`
- `UNDO` -> `OK UNDO <op>` or `ERR EMPTY_HISTORY`

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR CATEGORY`, `ERR MODE`, `ERR DUP_ID`,
`ERR NO_PLACE`, `ERR SELF_ROUTE`, `ERR NO_PATH`, `ERR EMPTY_HISTORY`,
`ERR CAPACITY`.

Undo history is bounded to the 256 most recent successful mutations; the oldest
entry is dropped when the bound is exceeded.
