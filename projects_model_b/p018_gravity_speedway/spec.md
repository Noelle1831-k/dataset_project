# Gravity Speedway — Model-B Specification

## Purpose
A deterministic, tick-driven anti-gravity racing command engine. Every race action is
a discrete `RUN`; no clock, RNG, graphics, or file I/O is used.

## Commands
- `REGISTER id=<id> craft=<VECTOR|PHOTON|NEBULA> accel=<1..20> handling=<1..20>`
  Creates a racer at distance 0 with 1000 energy and status `READY`.
- `RUN id=<id> throttle=<1..10> steer=<-5..5>`
  Computes an integer segment gain and energy cost, updates distance, best gain,
  run count, and status.
- `TUNE id=<id> [accel=<1..20>] [handling=<1..20>]`
  Replaces one or both handling attributes. At least one is required.
- `ROLLBACK n=<1..32>`
  Restores the state before the last `n` successful mutations.
- `FILTER [craft=<craft>] [status=<status>]`
  Lists matching racers in ascending id order.
- `LEADERBOARD [limit=<1..64>] [craft=<craft>] [status=<status>] [stats=<0|1>]`
  Ranks by distance descending, best gain descending, runs ascending, then id.
- `EXIT` / `QUIT` ends input processing.

## Integer model
`capacity = accel*25 + craft_accel_bonus + handling*10 + craft_handling_bonus`;
`gain = max(25, capacity*throttle - abs(steer)*12*throttle)`;
`cost = max(5, throttle*30 + abs(steer)*10 - handling*2)`.
Energy must cover the cost before a run. The finish line is 12000 distance units.
A racer below or at 250 energy is `LOW`; reaching the line is `FINISHED`.

## Output
Successful commands print `OK ...`, collections print canonical records and an `END`
line, and all recoverable errors print one `ERR <CODE>` line. Input errors never
change the process exit code; EOF or EXIT exits with code 0.
