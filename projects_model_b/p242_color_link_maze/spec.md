# Color Link Maze — Model B

Pure stdin -> stdout line protocol engine. Blank lines are ignored; `EOF`, `EXIT` and `QUIT` end with exit code 0.

## Commands
- `INIT W H` — create an empty W x H maze (`1 <= W,H <= 64`). Resets links and history.
- `PLACE id color row col` — place one block. Colors: `RED BLUE GREEN YELLOW`; ids `1..9999`; cell must be in bounds and empty.
- `LINK a b` — connect two adjacent same-color blocks (Manhattan distance 1). Duplicate, self, color-mismatch and non-adjacent links are rejected.
- `UNDO` — restore the registry snapshot preceding the latest successful `PLACE` or `LINK`.
- `EVAL` — score links and same-color connected components: `score = 10*links + 5*sum(size-1) + 25*complete_components`.
- `QUERY BLOCKS [color=COLOR]`, `QUERY LINKS`, `QUERY TOP n`, `QUERY STATS`, `QUERY HISTORY`.
- `EXIT` / `QUIT` — stop.

## Output conventions
Successful mutation lines begin `OK`; rejected commands print one `ERR <CODE>` line. Every command exits 0. Integers are exact; mean degree is reported in basis points with non-negative floor division. Sorting is deterministic: blocks by color/row/col/id; links by endpoint pair; leaderboard by link count desc, color score desc, color name asc.
