# Maze Escape Challenge — Model-B CLI Specification

## Protocol
Pure `stdin` to `stdout`. One command per line, fields are `key=value` tokens.
Blank lines are ignored. `EXIT` or EOF terminates with status 0. Invalid input
always prints one `ERR <CODE>` line and the session continues.

Commands: `INIT`, `MOVE`, `UNDO`, `INSPECT`, `SCORE`, `STATS`, `EXIT`.

## Maze
A level creates a rectangular maze with `height = 7 + (level-1) % 3` and
`width = 8 + (level-1) % 4`. Start is `0,0`; exit is `height-1,width-1`.
A guaranteed corridor runs along row 0, down column `width-2`, then along the
bottom row to the exit. Border cells are walls unless they belong to that
corridor or are the exit. Non-corridor interiors are deterministic walls or
floors. Corridor traps satisfy `(r*31 + c*17 + level*19) % 23 == 0` and are
never placed on start or exit.

## Commands and output
- `INIT level=<1..20> budget=<40..2000>`
  `OK INIT run=Rn level=L budget=B size=HxW start=0,0 exit=x,y`
- `MOVE run=Rn dir=N|E|S|W`
  A step costs 1 energy; entering a trap costs 2 extra and increments traps.
  Reaching the exit sets `ESCAPED`; zero remaining energy sets `EXHAUSTED`.
  `OK MOVE run=Rn pos=r,c tile=TYPE steps=S energy=E status=STATUS`
  On escape the line also ends with ` score=V`.
  Errors: `ERR NOT_FOUND`, `ERR STATE`, `ERR BOUNDS`, `ERR WALL`, `ERR BAD_ARG`.
- `UNDO run=Rn count=<1..100>`
  Restores the snapshots of the last `count` moves. If fewer snapshots exist,
  prints `ERR EMPTY` and changes nothing.
  `OK UNDO run=Rn reverted=K pos=r,c steps=S energy=E status=STATUS`
- `INSPECT run=Rn` or `INSPECT run=Rn cell=r,c`
  `OK INSPECT run=Rn pos=r,c tile=TYPE steps=S energy=E traps=T status=STATUS`
  `OK INSPECT run=Rn cell=r,c type=TYPE`
- `SCORE run=Rn`
  Integer score = `max(0, 400 + level*80 + max(0, 1200 - distance*35)
  + energy*2 - traps*30 + status_bonus)`, where distance is Manhattan and
  status bonus is `600` escaped, `-250` exhausted, otherwise `0`.
  `OK SCORE run=Rn value=V status=STATUS steps=S energy=E traps=T`
- `STATS`
  `OK STATS runs=N active=A escaped=E exhausted=X avg_score=V median_steps=M p90_steps=P outliers=O top=<ranked top 3 or none>`
  Ranks sort by score descending, steps ascending, then numeric run id.
  Median is the lower median; p90 uses the nearest-rank definition; an outlier
  is a run whose steps exceed twice the median.
- `EXIT` prints `BYE`.

## Errors
`ERR SYNTAX`, `ERR UNKNOWN_CMD`, `ERR BAD_ARG`, `ERR NOT_FOUND`,
`ERR BOUNDS`, `ERR WALL`, `ERR EMPTY`, `ERR STATE`.
All arithmetic is integer-only and all tie-breaks are explicit.
