# Street Racers - Model B CLI

Deterministic stdin -> stdout simulation. Every command prints either `OK ...`
or `ERR <CODE>`; invalid input never crashes and always exits 0. Blank lines are
ignored. `EXIT`, `QUIT`, or EOF stop cleanly.

## Commands
- `INIT [max=N]` reset the garage (default max 8, range 1..32).
- `REGISTER id=... crew=... class=stock|muscle|tuner speed=0..100 handling=0..100 nitro=0..100`
- `TUNE id=... stat=speed|handling|nitro delta=-20..20` clamps the stat to 0..100.
- `RUN id=... route=city|highway|alley traffic=0..10 heat=0..10` records one race.
- `UNDO` restores the most recent mutating command.
- `STANDINGS [class=all|stock|muscle|tuner] [sort=total|best|runs|id] [limit=1..20] [min=0..10000]`
- `STATS [class=all|stock|muscle|tuner]` integer-only rollup of race results.
- `EXIT` / `QUIT` terminate with status 0.

## Scoring
All arithmetic is exact integer arithmetic. Routes weigh speed, handling and
nitro differently, subtract traffic/heat hazards, and clamp at zero. A racer is
busted when heat is at least 8 with handling below 60, or on an alley run with
traffic at least 7 and speed at least 85. Busts score zero. Rankings tie-break
by total, best, runs, then id. Statistics use floor means/medians and the
90th-percentile nearest-rank index `((n-1)*90)//100`.
