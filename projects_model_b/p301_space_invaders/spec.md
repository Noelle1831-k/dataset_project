# Space Invaders Deterministic CLI

Seven commands are read from stdin, one per line. Blank lines are ignored and
`EXIT` (or `QUIT`) terminates with status 0. Arguments use `key=value` form.

- `INIT width=5..20 shields=0..10` resets the sector, roster and history.
- `SPAWN kind=SCOUT|DRONE|TANK x=0..width-1 hp=1..5` adds an alien.
- `MOVE delta=-3..3` moves the ship without leaving the sector.
- `FIRE id=<id>` damages one living alien; destroying it awards points.
- `STEP n=1..20` advances deterministic alien patrol ticks.
- `ROLLBACK steps=<n>` restores an earlier successful mutation frame.
- `REPORT [view=state|roster|stats|top] [kind=...] [n=1..20]` prints reports.

All arithmetic is integer-only. Invalid input produces `ERR <CODE>` on one line
and the process keeps running. Exit status is always 0 except for I/O failure.
