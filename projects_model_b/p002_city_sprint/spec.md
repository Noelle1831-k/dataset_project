# City Sprint (Model B)

Deterministic stdin/stdout race-management simulator. Blank lines are ignored. Every
invalid command prints `ERR <CODE>` and the process still exits 0. `EXIT`, `QUIT` or EOF
terminate the session.

## Commands

- `REGISTER id=<id> car=<VIPER|PHANTOM|COMET|TITAN> pace=<0..100> grip=<0..100>`
- `SPRINT id=<id> laps=<1..8> traffic=<0..100> [weather=DRY|WET]`
- `PENALTY id=<id> points=<1..50>`
- `UNDO`
- `FILTER [status=<READY|RACED|PENALTY|BANNED>] [car=<model>] [min_net=<integer>]`
- `LEADERBOARD [metric=<net|best|runs>] [k=<1..20>]`
- `INSPECT id=<id>`
- `REPORT`
- `EXIT` / `QUIT`

IDs are 1-12 lowercase ASCII letters, digits or underscores. Sprint time is an exact
integer millisecond value; championship points are integer floored values. `best` uses
-1 before a racer has completed a sprint. `net = score - penalty`. Rankings break ties by
ascending ID; `best` ranks ascending, all other metrics descending.

## Sprint math

`lap = 2000 + traffic*12 + (100-pace)*18 + (100-grip)*10 + car_factor` where
VIPER=0, PHANTOM=40, COMET=-25, TITAN=60. WET adds
`180 + (100-grip)*7 + traffic*3`. `time = lap*laps`,
`points = max(0, 1200 - time/8)` using non-negative integer division. The racer's score
and run count increase, best time is minimized, and status becomes `RACED`.

A penalty accumulates and sets `PENALTY`; at 100 or more accumulated penalty points the
racer is `BANNED` and may not sprint. `UNDO` restores the registry snapshot preceding the
latest successful mutating command and prints the remaining journal depth.

## Output grammar

`REGISTER`: `OK REGISTER id=... status=READY score=0 best=-1 penalty=0`
`SPRINT`: `OK SPRINT id=... time=... points=... best=... runs=... score=... status=RACED`
`PENALTY`: `OK PENALTY id=... penalty=... status=...`
`UNDO`: `OK UNDO remaining=...`
`INSPECT`: `RACER id=... car=... pace=... grip=... status=... score=... penalty=... net=... best=... runs=...`
`FILTER`: `FILTER count=...` then `RACER ...` rows in ascending ID order.
`LEADERBOARD`: `LEADERBOARD metric=... count=...` then `RANK <n> id=... value=...` rows.
`REPORT`: `REPORT total=... ready=... raced=... penalty=... banned=... avg_net=... median_best=... p90_best=... top_car=...`
