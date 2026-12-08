# Turbo Drift Extreme - Model B CLI Contract

Pure stdin -> stdout, one command per non-blank line. Commands are case-insensitive;
field keys and named values are normalized to lowercase except car/track codes which
are uppercased. Every accepted command is independent and state persists between lines.

## Commands
- `REGISTER id=<id> car=<car> grip=<0..100> power=<0..100> style=<0..100>`
- `TUNE id=<id> grip=<0..100> power=<0..100> style=<0..100>`
- `RUN id=<id> track=<COAST|HARBOR|CANYON|NIGHT> entry=<10..200> angle=<5..90> combo=<0..10> clean=<0|1>`
- `UNDO` (restore the driver snapshot from the latest mutating command; chainable)
- `FILTER [car=<car>] [min_score=<integer>]`
- `LEADERBOARD [n=<1..64>]` (default 5)
- `STATS`
- `EXIT` or `QUIT` (exit code 0; no output)

Identifiers are 1..12 alphanumeric/underscore characters. No duplicate registration.

## Score (integer only)
`pressure = grip + power`
`raw = (entry * angle * (100 + pressure)) // 1000`
`mult = COAST:100, HARBOR:110, CANYON:125, NIGHT:90`
`score = (raw * mult) // 100 + combo * (10 + style) + (entry if clean else 0)`

A run increases `runs` and `total`, and raises `best` only when strictly greater.

## Output
- `OK REGISTER <id>`
- `OK TUNE <id> grip=<g> power=<p> style=<s>`
- `OK RUN <id> score=<score> best=<best> runs=<runs>`
- `OK UNDO <kind> <id>` where kind is REGISTER/TUNE/RUN
- `OK FILTER <count>` followed by `ITEM <id> <best> <car>` lines, sorted by id
- `OK LEADERBOARD <n>` followed by `RANK <pos> <id> <best> <car>` lines
- `OK STATS drivers=<n> runs=<n> mean=<n> median=<n> p90=<n> max=<n>`
- Errors are exactly `ERR ARG`, `ERR CMD`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`.
All invalid input is non-fatal and exit code remains 0. Blank lines are ignored.
