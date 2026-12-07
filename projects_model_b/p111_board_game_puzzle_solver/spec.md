# Board Game Puzzle Solver — CLI contract

Pure stdin to stdout. Blank lines and lines beginning with `#` are ignored. Each
non-empty line is `COMMAND key=value ...`; arguments are whitespace separated.
All diagnostics are `ERR <CODE>` on stdout and leave the process exit code at 0.
`QUIT`, `EXIT`, or EOF stops the engine.

## Constants and bounds

- Grid: `rows` and `cols` each in `2..16`.
- Move budget: `1..500`; goal score: `0..100000`.
- Piece position: `0 <= x < rows`, `0 <= y < cols`.
- Piece value: `1..999`; piece cost: `1..200`.
- Id: 1..16 characters from letters, digits, `_`, and `-`.
- Kinds: `TILE` (multiplier 1), `BONUS` (multiplier 2), `TRAP` (multiplier -1).
- Add stager capacity 1000; play/undo journal capacity 1000.

## Commands

`INIT rows=R cols=C budget=B goal=G` resets every piece, play, journal entry, and
score. Output: `OK INIT rows=R cols=C budget=B goal=G`.

`ADD id=ID x=X y=Y value=V cost=C kind=K` stages a candidate. Candidate cells may
overlap; committing is what reserves a cell. Output:
`OK ADD id=ID x=X y=Y value=V cost=C kind=K points=P status=STAGED`.

`PLAY id=ID` commits a staged candidate if its cell is free and the budget covers
its cost. Points are value times the kind multiplier. Moves counts current
committed plays. Output:
`OK PLAY id=ID tick=M score=S budget_remaining=B`.

`UNDO` restores the most recent successful `PLAY`: its cell, points, budget and
move counter. Output: `OK UNDO id=ID tick=M score=S budget_remaining=B`.
An empty play journal yields `ERR EMPTY`.

`EVAL` reports integer board metrics:
`OK EVAL score=S coverage_bp=CB progress_bp=PB budget_used=BU moves=M goal_met=F`.
Coverage is `played_cells*10000/(rows*cols)` (floor). Progress is 10000 when the
goal is zero, otherwise `clamp(score*10000/goal, 0, 10000)`. Goal met is 1 when
score is at least the goal.

`QUERY` accepts optional `kind=K`, `status=STAGED|PLAYED|ANY`, `min_value=N`,
`sort=id|x|y|value|cost|points|status`, `order=asc|desc`, and `limit=N`.
Default: all kinds, `status=ANY`, `min_value=0`, `sort=id`, `order=asc`, and no
limit. Ties always break by id ascending. Output starts with `RESULT count=N`
followed by `PIECE id=... x=... y=... value=... cost=... kind=... status=...
points=...` lines.

`STATS` reports all staged and committed pieces:
`OK STATS pieces=N staged=S played=P mean_value=AVG median_value=MED
p90_value=P90 min_value=MIN max_value=MAX score=SC coverage_bp=CB`.
All unsigned integer divisions floor. Empty statistics are zero.

## Error codes

`SYNTAX`, `UNKNOWN_CMD`, `NO_INIT`, `BOUNDS`, `DUP_ID`, `NOT_FOUND`, `STATE`,
`OCCUPIED`, `BUDGET`, `EMPTY`, `CAPACITY`.
