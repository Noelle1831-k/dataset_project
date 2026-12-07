# Block Slide Escape — deterministic CLI specification

The engine reads whitespace-separated line commands from stdin and writes canonical lines to
stdout. Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminates with status 0. Every invalid
command is reported as one `ERR <CODE>` line and also exits 0.

## Commands

- `INIT w=<3..25> h=<3..25> start=<r,c> exit=<r,c>` — build or reset the board. Start and exit
  must differ and both lie in bounds. A new INIT clears all blocks, counters, and journal history.
- `PLACE r=<row> c=<col>` — add a numbered movable block on an empty non-start/non-exit cell.
  Blocks receive monotonically increasing ids within the current board history.
- `MOVE dir=U|D|L|R` — move the player one cell. If the next cell contains a block, push the
  whole contiguous chain by one cell. A wall or a chain with no free destination is rejected.
  Reaching the exit sets `status=ESCAPED`.
- `UNDO [n=<1..10>]` — restore up to n journal snapshots (default 1); reports the actual number.
- `STATE` — one header line, sorted block lines, then `END blocks=<n>`.
- `QUERY cell r=<r> c=<c>` — inspect one cell.
- `QUERY near r=<r> c=<c> radius=<0..50> k=<1..20>` — nearest blocks by Manhattan distance,
  ties ordered by id.
- `QUERY top k=<1..20> by=row|col` — block snapshot ordered by row/column then id.
- `REPORT` — integer score, action statistics and grade.
- `EXIT` / `QUIT` — write `BYE` and stop.

## Output examples

```
OK INIT w=5 h=5 start=0,0 exit=4,4
OK PLACE id=1 r=1 c=0 blocks=1
OK MOVE r=1 c=1 shifted=1 moves=1 status=ONGOING
CELL r=1 c=0 type=EMPTY
```

All arithmetic is integer-only: Manhattan distance, floor mean, lower median, a fixed p90
index, and score `max(0, action_points + escape_bonus - distance*2 - undos*3)`. Exit codes are
always 0. Error codes distinguish syntax, bounds, occupancy, blocked movement and empty undo.
