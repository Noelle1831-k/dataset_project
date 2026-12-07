# Breakneck Racer - Model B Engine Spec

## Protocol
Line oriented stdin -> stdout. Blank lines are ignored. Every malformed command,
bad argument or rejected domain action prints one `ERR <CODE>` line and keeps the
process alive with exit code 0. `EXIT` prints `BYE` and stops; EOF also stops.
Commands and keys are case-sensitive uppercase commands and lowercase keys.

## Commands
- `REGISTER car=<id> speed=<100..400> accel=<10..100> grip=<10..100>`
- `TUNE car=<id> [speed=<-40..40>] [grip=<-40..40>] [repair=<0..40>]`
- `RACE car=<id> track=<2..12 chars> mode=<push|steady|eco>`
- `ROLLBACK n=<1..32>`
- `FILTER [min_points=<0..100000>] [min_races=<0..100000>] [status=<all|ready|retired>]`
- `LEADERBOARD k=<1..10> [sort=<points|best|races>]`
- `EXIT`

## Deterministic race model
All arithmetic is non-negative integer floor division. Track signature:
`sig = 7`, then for each ASCII byte `sig = (sig * 31 + byte) % 1000003`.
`track_bp = 9000 + (sig % 21) * 100`.

Mode constants:
- push: score_bp 11800, tick_penalty 0, base_damage 16
- steady: score_bp 10000, tick_penalty 120, base_damage 6
- eco: score_bp 8800, tick_penalty 350, base_damage 0

`raw = speed*2 + accel*3 + grip*4`
`points = ((raw * score_bp) // 10000 * track_bp) // 10000`
`ticks = 2400 + (400-speed)*2 + (100-accel)*4 + (100-grip)*3 + (sig%97)*3 + tick_penalty`
`add_damage = max(0, base_damage + sig%17 - grip//20)`
A race is DNF and scores 0 when accumulated damage reaches 100. Retired cars
(damage >= 100) reject RACE until TUNE repair lowers damage below 100.

## State and ordering
A maximum of 64 cars and 256 results are retained. Successful mutations are
journalled with the prior car snapshot and prior result count; `ROLLBACK n`
restores exactly n successful mutations. Filtering and leaderboards order by
car id ascending for deterministic ties; leaderboard primary keys sort
descending. Metrics use integer mean and lower-space median:
sorted points, odd -> middle, even -> floor((lower+upper)/2).
