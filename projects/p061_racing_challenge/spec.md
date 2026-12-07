# Racing Challenge CLI

Deterministic stdin/stdout racing strategy engine. Blank lines are ignored; `QUIT` or EOF
terminates with exit code 0. Every number in the protocol is a non-negative integer
millisecond or a bounded integer attribute; no floating point is used anywhere.

## Setup

`INIT <track> <laps>` starts a race. Tracks: `city`, `desert`, `alpine`, `coast`.
Laps are in `1..50`. INIT clears drivers and undo history.

## Drivers

`ADD <id> <vehicle> <skill> <consistency>` registers a driver.
- id: 1-16 letters/digits/underscore, unique
- vehicles: `bolt`, `comet`, `titan`, `viper`
- skill and consistency: integers `0..100`

`TUNE <id> <skill> <consistency>` changes the setup.
`BOOST <id> <amount>` adds boost energy (integer `1..100`), capped by vehicle capacity.
`DROP <id>` removes a driver.

## Race execution

`RUN <id>` simulates every lap of the configured race with deterministic hazard checks
and automatic boost use while energy lasts. Each run records its total; a driver keeps
the best total and best single lap over all runs, plus a cumulative clean-lap count.

`UNDO` restores the snapshot taken before the most recent ADD, TUNE, BOOST, RUN or DROP.

`QUERY <id>` prints:
`DRIVER <id> <vehicle> <skill> <consistency> <boost> <runs> <best_total> <best_lap> <clean_laps>`
where `best_total` and `best_lap` are `-1` before the first run.

`RANK [limit]` prints `RANK <count>` followed by ranked rows
`#<pos> <id> <total_ms> <best_lap>`, ascending best total then ascending id.
The optional limit is `1..64` (default 64).

`STATS` prints:
`STATS drivers=<n> completed=<n> runs=<n> mean=<m> median=<med> fastest=<id> fastest_lap=<l> boost=<total>`
where mean is the floor integer mean of completed best totals, median is the integer
median (floor of the two middle values for an even count), fastest is the minimal best
total (ties by ascending id), and fastest_lap is the minimal lap over completed drivers.

## Errors

Invalid input prints `ERR <CODE>` and never terminates the session. Codes:
`SYNTAX`, `UNKNOWN`, `NO_RACE`, `BAD_TRACK`, `BAD_LAPS`, `BAD_ID`, `BAD_VEHICLE`,
`BAD_SKILL`, `BAD_CONSISTENCY`, `DUP_ID`, `CAPACITY`, `NOT_FOUND`, `BAD_AMOUNT`,
`BAD_LIMIT`, `EMPTY_HISTORY`.
