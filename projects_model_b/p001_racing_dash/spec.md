# Racing Dash (Model B)

Deterministic stdin/stdout racing-strategy engine. Each command is one line of
space-separated `key=value` tokens. Blank lines are ignored. `EXIT`, `QUIT`, or
EOF terminates with status 0. Invalid input prints `ERR <CODE>` and never stops
the session.

## Commands
- `INIT track=<name> laps=<1..9>` — start a fresh race; history is cleared.
- `REGISTER car=<id> name=<name> power=<40..100> grip=<20..90>` — add one of at
  most eight cars.
- `GRID car=<id> lane=<1..4>` — place a registered car on the starting grid.
- `STEP n=<1..50>` — advance that many deterministic ticks. Every car must be
  gridded. Each tick adds `power*6 + grip*3 + (5-lane)*10 + 35 - traffic -
  fatigue`, where `traffic=((tick*13+lane*7+len(name)*3)%31)*2` and
  `fatigue=0` above 39 energy, otherwise `(40-energy)*3`. Energy costs
  `1+(power*2+grip)//100`. A car finishes upon reaching `laps*10000`.
- `ATTACK car=<id> target=<id>` — a gridded, active attacker within 800 units
  behind an active target spends 15 energy, gains 250 units while the target
  loses 150 (floored at zero).
- `UNDO n=<1..20>` — restore the state before the last `n` mutating commands.
- `REPORT view=state|standings|stats` — state summary, filtered/sorted
  leaderboard (`status`, `min_energy`, `sort`, `top`), or integer statistics.

## Numeric rules
All distances are non-negative integer units. Means and medians use floor
division. Standings sort finishers first by finishing tick/order, then distance
descending and car id ascending. Ties always resolve by id. There is no clock,
randomness, network, or file access.

## Errors
`BAD_SYNTAX`, `BAD_ARG`, `MISSING_ARG`, `DUPLICATE_ARG`, `UNKNOWN_COMMAND`,
`NOT_INIT`, `ALREADY_INIT`, `BAD_ID`, `BAD_NAME`, `DUPLICATE_CAR`,
`NOT_REGISTERED`, `ALREADY_GRIDDED`, `GRID_FULL`, `NOT_READY`, `NO_CARS`,
`BAD_TARGET`, `TOO_FAR`, `LOW_ENERGY`, `EMPTY_HISTORY`, `RACE_OVER`.
