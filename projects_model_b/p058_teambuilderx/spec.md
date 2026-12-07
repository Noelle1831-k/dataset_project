# TeamBuilderX — Model-B specification

Pure stdin to stdout line protocol. Blank lines are ignored; `EXIT`, `QUIT`, or EOF terminate with code 0.

## State
A roster of athletes keyed by id, a budget (initial 100000), and a journal of pre-action snapshots.
Sports: `basketball football baseball hockey`. Roles: `guard forward center pitcher catcher goalie defender striker winger quarterback`.

## Commands
- `SIGN id sport role rating salary` — add an athlete; unique id, rating 1..99, salary 0..50000, salary is paid from budget. Output `OK SIGN id=... sport=... rating=... budget=...`.
- `TRAIN id delta` — delta 1..10, cost delta*500; raises rating by delta capped at 99, increments sessions. Output `OK TRAIN id=... rating=... sessions=... budget=...`.
- `TRADE id price` — price 0..100000; removes athlete and credits price. Output `OK TRADE id=... price=... roster=... budget=...`.
- `MATCH sport strength` — strength 0..150; uses that sport's roster. `power = floor(avg_rating) + min(12,total_sessions) + min(8,n*2)`. Strictly greater wins (+5000), equal draws (+1000), otherwise loses (-2000 floored at zero). Output `MATCH WIN|DRAW|LOSS power=... opp=... budget=...`.
- `ROLLBACK n` — n 1..99; restore state from n successful mutations ago and drop those journal entries. Output `OK ROLLBACK n=... roster=... budget=...`.
- `REPORT [sport] [top]` — aggregate roster metrics and a rating/sessions/id ordered top list; optional sport filter and top size 1..10. Output one canonical key=value line.
- `EXIT` / `QUIT` — exit 0.

## Errors
All invalid input prints exactly `ERR <CODE>` and continues, ending with exit 0. Codes: `BAD_SYNTAX`, `BAD_TYPE`, `RANGE`, `UNKNOWN`, `DUPLICATE`, `NOT_FOUND`, `EMPTY`, `NO_ROSTER`, `FUNDS`.
Integer arithmetic only; no clocks, randomness, network, or external files.
