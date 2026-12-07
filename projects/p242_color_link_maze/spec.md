# Color Link Maze — deterministic CLI specification

A grid puzzle engine. The player registers two colour anchors per colour and then
draws one continuous orthogonal path that joins them. All arithmetic is integer
only; every coordinate is 1-based and every failure is reported as `ERR <CODE>`
on stdout with exit status 0.

## Commands

| Command | Form | Success output |
| --- | --- | --- |
| `INIT` | `INIT <rows> <cols>` | `OK INIT <rows> <cols>` |
| `NODE` | `NODE <color> <r> <c>` | `OK NODE <color> <r> <c> <anchorCount>` |
| `LINK` | `LINK <color> <len> <r1> <c1> ...` | `OK LINK <color> <len> <added>` |
| `UNDO` | `UNDO` | `OK UNDO NODE <color> <r> <c>` / `OK UNDO LINK <color> <len>` |
| `QUERY` | `QUERY CELL <r> <c>` | `CELL <r> <c> <color|.>` |
| `QUERY` | `QUERY COLOR <k>` | `COLOR <k> <n>` plus ` r,c` pairs |
| `QUERY` | `QUERY BOARD` | `BOARD <rows> <cols>` plus one row per line |
| `QUERY` | `QUERY ANCHORS <k>` | `ANCHORS <k> <n>` plus ` r,c` pairs |
| `SCORE` | `SCORE` | `SCORE <value>` |
| `STATS` | `STATS` | `STATS links=.. anchors=.. covered=.. total=.. coverage_bp=.. longest=.. meanlen=.. pending=.. top=..` |

`QUIT` or EOF terminates with status 0. Blank lines are ignored.

## Domain rules

* Grid is `rows x cols`, both in `1..20`; colours are `1..9`; a path holds `2..400` cells.
* A colour accepts at most two anchors; anchors may not share a cell.
* A link is valid only when: the colour has exactly two anchors; no link for the
  colour exists yet; no cell repeats; consecutive cells are orthogonally
  adjacent (manhattan distance 1); the first and last cells are the two anchors;
  and no cell is owned by a different colour.
* A link stores the previous colour of every cell it covers so that `UNDO`
  restores the board exactly.
* `added = 100 + 10 * (len - 2)` is reported by `LINK`.

## Score and statistics

```
pending          = colours with two anchors and no link
link_component   = sum over links of (100 + 10 * (len - 2))
full_bonus       = 250 if covered == rows*cols and pending == 0 and links > 0 else 0
score            = link_component - 15 * pending + full_bonus
coverage_bp      = covered * 10000 // (rows * cols)
meanlen          = total_link_len // links   (0 when links == 0)
top              = top three colours by covered cells, ties by ascending colour id
```

## Error codes

`NOINIT CMD ARGS RANGE COLOR OCCUPIED LIMIT ANCHOR EXISTS DUPCOORD GAP ENDPOINT BLOCKED EMPTY`

Validation order for `LINK`: `ARGS`, `COLOR`, `RANGE`, `ANCHOR`, `EXISTS`,
`DUPCOORD`, `GAP`, `ENDPOINT`, `BLOCKED`.
