# Video Stitcher (Model-B)

Pure stdin -> stdout. Blank lines ignored; `EXIT`, `QUIT`, or EOF ends with status 0.
All numeric work is exact integer arithmetic. Errors are `ERR <CODE>` and never mutate state.

## Commands
- `REGISTER id=.. duration=.. fps=.. width=.. height=.. bitrate=.. quality=..`
- `UPDATE id=.. [duration=..] [fps=..] [width=..] [height=..] [bitrate=..] [quality=..]`
- `REMOVE id=..`
- `STITCH project=.. clips=c1,c2 mode=cut|fade|wipe overlap=..`
- `INSPECT clip=.. | project=.. | history`
- `QUERY mode=filter ...` / `mode=rank metric=total|smooth|clips limit=..` / `mode=stats scope=clips|projects metric=..`
- `ROLLBACK steps=..`
- `EXIT` / `QUIT`

`STITCH` joins 2..8 distinct clips. Effective transition overlap is cut=0,
fade=min(requested,min(adjacent durations)//2), wipe=min(requested,min(adjacent)//3).
Project smoothness (0..10000) starts at the floor mean clip quality times 10, then
subtracts fps/pixel/bitrate mismatch penalties and adds a mode bonus. Alerts are
`LONG_FORM` above 180000 ms and `LOW_SMOOTHNESS` below 6000 bps.
