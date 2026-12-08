# SportGame Training Planner (Model B)

Line-oriented deterministic training simulator. Blank lines are ignored; `EXIT` and `QUIT`
stop the process with status 0. All malformed or rejected commands print `ERR <CODE>` and keep
the session alive. Successful mutations are visible to later commands.

## Commands

- `INIT athlete=<id> sport=<RUN|SWIM|CYCLE|ROW> equipment=<NONE|BASIC|ADVANCED>`
  Creates an athlete. Duplicate ids return `ERR DUP`.
- `PLAN athlete=<id> goal=<ENDURANCE|SPEED|STRENGTH|RECOVERY> readiness=<0..100> minutes=<10..240>`
  Creates a pending session with equipment-adjusted sets/reps. Plan ids are global `P0001` style.
- `COMPLETE athlete=<id> session=<id> effort=<0..100>`
  Scores a pending plan, adds to the athlete total and fatigue, and journals a snapshot.
- `ROLLBACK athlete=<id> steps=<1..10>`
  Replays the newest journal snapshots for that athlete and reopens their plans.
- `REPORT athlete=<id>`
  Prints session count, total, floor average, best, lower median, fatigue and a total band.
- `LEADERBOARD [sport=<sport>] [top=<1..20>]`
  Ranked by total descending, sessions descending, then athlete id ascending.
- `INSPECT athlete=<id>` or `INSPECT session=<id>`
  Prints profile or plan details.

Target load is `minutes * (readiness + 20) // 10`. A completed score is
`target * (50 + effort // 2) // 100 + sets * reps // 4`. Fatigue rises by
`3 + effort // 20`, capped at 100. All arithmetic is non-negative integer arithmetic.

## Errors

`ERR SYNTAX` (malformed pairs/key names), `ERR CMD` (unknown verb), `ERR ARG` (missing,
unknown, out-of-range or invalid enum value), `ERR DUP`, `ERR NOT_FOUND`, `ERR STATE`,
`ERR EMPTY`, `ERR CAP`.
