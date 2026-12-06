# Color Link Puzzle CLI

A deterministic stdin/stdout puzzle simulation. The board is at most 10 x 10.
Cells are 1-based. Colors are integers 1..9. Commands are case-insensitive.
Blank lines are ignored; EOF and QUIT exit with status 0. Invalid input prints
`ERR <CODE>` and leaves state unchanged.

## Commands
- `INIT R C` resets an empty board, score, counters, and history.
- `ADD r c color` places one block on an empty in-bounds cell.
- `LINK r1 c1 r2 c2` clears two same-color endpoints using the shortest
  orthogonal path through empty cells.
- `UNDO` restores the state before the most recent ADD or LINK.
- `QUERY CELL r c` prints the cell, `QUERY COLOR k` prints its block count,
  `QUERY FREE` prints the empty-cell count.
- `RANK K` lists up to K legal links, best first, with deterministic ties.
- `STATS` prints totals, average gain, and a color histogram.

## Link score
`steps` is the number of edges in the shortest path. The gain is
`100 + 5 * color + 10 * (steps - 1)`, always an integer. Ranking order is
gain descending, steps ascending, then endpoint coordinates ascending.

## Output shapes
`OK INIT R C`
`OK ADD r c color`
`OK LINK r1 c1 r2 c2 color steps gain score`
`OK UNDO score moves links`
`CELL r c <color|.>`
`COLOR color count`
`FREE n`
`RANK n` followed by `CAND i r1 c1 r2 c2 color steps gain`
`STATS score=<n> moves=<n> adds=<n> links=<n> filled=<n> empty=<n> colors=<n> avg_gain=<n>`
`HIST color count share_bp` for each present color, count-desc then color-asc.

## Error codes
`ARGS`, `ARG`, `RANGE`, `NOSTATE`, `OCCUPIED`, `EMPTY`, `COLOR`, `SAME`,
`NO_PATH`, `UNDO_EMPTY`, `K`, `UNKNOWN`.
