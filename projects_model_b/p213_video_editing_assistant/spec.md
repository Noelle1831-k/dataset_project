# Video Editing Assistant (Model B)

Integer-only stdin/stdout protocol for a deterministic edit planner.

## Commands
- `REGISTER id=<id> dur=<ms 1000..600000> quality=<0..100> motion=<0..100> tilt=<0..100>`
  Adds a clip. Score is basis points 0..10000:
  `score = quality*60 + (100-abs(motion-45))*25 + (100-abs(tilt-50))*15`.
  Action priority: `dur>180000` TRIM, `quality<45` COLOR_BOOST, `motion>=78` STABILIZE,
  `tilt>=68` REFRAME, `score>=7200` KEEP, else BALANCE.
- `UPDATE id=<id> [quality=..] [motion=..] [tilt=..]` recomputes score/action.
- `REMOVE id=<id>` deletes a clip.
- `ROLLBACK n=<1..64>` undoes the last n recorded mutations.
- `FILTER [qmin=..] [qmax=..] [dmax=..] [action=..] [sort=score|id|duration] [order=asc|desc] [k=..]`
- `LEADERBOARD k=<1..50> [metric=score|quality|duration] [order=asc|desc]`
- `REPORT` prints count, total duration, floor mean/median, p90 and modal action.
- `EXIT` / `QUIT` / EOF terminate with status 0.

All malformed input prints one `ERR <CODE>` line and keeps the process alive.
Codes: `CMD`, `ARG`, `RANGE`, `DUP_ID`, `NOT_FOUND`, `EMPTY`.
Tie-breaks are ascending clip id. All arithmetic uses non-negative integer floors.
