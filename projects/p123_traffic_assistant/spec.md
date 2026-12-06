# Traffic Assistant CLI

One case-insensitive command per line. Blank lines are ignored. `QUIT` exits with status 0.
All numeric values are integers. Invalid commands print one `ERR <CODE>` line and leave state untouched.

## State

A road is an undirected edge with id, endpoint names, length (1..100000), quality basis points
(0..10000), flow (0..100000), and accident severity (0..5). Road and endpoint ids are tokens of
at most 20 ASCII alphanumeric, `_`, or `-` characters and are case-sensitive.

## Commands

- `ROAD <id> <u> <v> <length> <quality>` creates a road; `u != v`; duplicate ids are rejected.
  Output `OK ROAD <id>`.
- `FLOW <id> <flow>` sets current flow. Output `OK FLOW <id> <flow>`.
- `ACCIDENT <id> <severity>` sets accident severity. Output `OK ACCIDENT <id> <severity>`.
- `QUALITY <id> <quality>` sets road quality. Output `OK QUALITY <id> <quality>`.
- `DEL <id>` removes a road. Output `OK DEL <id>`.
- `ROUTE <u> <v> <mode>` computes the minimum integer cost path using `fast`, `safe`, or `eco`.
  Output `ROUTE <cost>`. Equal endpoints cost 0. Missing endpoints use `ERR UNKNOWN_NODE`.
- `TOP <k>` ranks 1..50 roads by descending congestion score, then ascending id. Each line is
  `RANK <position> <id> <score>`, followed by `END`.
- `LIST [node]` lists all roads or roads incident to a node, ordered by id. Each line is
  `ROAD <id> <u> <v> <length> <quality> <flow> <accident>`, followed by `END`.
- `STATS` prints `STATS <roads> <total_flow> <total_accidents> <avg_quality> <congested> <busiest>`.
  Average quality is floor division. Congested means flow >= 7000. Busiest is highest flow with
  the lexicographically smallest id on ties, or `-` when empty.
- `UNDO` reverses the last successful state-changing command and prints `OK UNDO <kind> <id>`.

## Codes

`ERR ARGS`, `ERR ID`, `ERR NUM`, `ERR RANGE`, `ERR DUP`, `ERR SELF`, `ERR NOTFOUND`,
`ERR MODE`, `ERR UNKNOWN_NODE`, `ERR NO_ROUTE`, `ERR NO_UNDO`, `ERR CMD`.

## Edge costs

- fast: `length*10 + flow/50 + accident*600 + (10000-quality)/10`
- safe: `length*12 + flow/100 + accident*3000 + (10000-quality)*3`
- eco: `length*8 + flow/30 + accident*1500 + (10000-quality)*2`

All divisions are floor divisions of non-negative integers. Congestion score is
`flow*2 + accident*500 + (10000-quality)`.
