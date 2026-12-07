# Board Game Challenge — Protocol Specification

A deterministic, integer-only board-game challenge engine. Every line read from
stdin is one command; every reply is one line on stdout. Blank lines are ignored,
`QUIT` (or EOF) terminates with exit code 0. Unknown or malformed input never
crashes: it produces `ERR <CODE>` and processing continues.

## Board model

A board is a `rows x cols` grid (`2 <= rows,cols <= 20`). Each cell `(r,c)` has a
static traversal cost derived purely from the scenario id:

```
cost(r,c) = ((r * 7 + c * 11 + scenario * 13) % 9) + 1      // 1..9
start_energy(scenario) = 100 + scenario * 10                 // 110..150
```

The player starts at `(0,0)`, which counts as visited. Cells may hold one
collectible token with value `1..99`; picking a token up adds its value to the
score. All arithmetic is exact non-negative integer arithmetic.

## Commands

| Command | Form | Success reply |
|---|---|---|
| `INIT` | `INIT <scenario> <rows> <cols>` | `OK INIT <scenario> <rows> <cols> <energy>` |
| `PLACE` | `PLACE <r> <c> <value>` | `OK PLACE <r> <c> <value>` |
| `MOVE` | `MOVE <dr> <dc>` | `OK MOVE <r> <c> <energy> <score>` |
| `UNDO` | `UNDO` | `OK UNDO <turn> <energy> <score>` |
| `QUERY` | `QUERY <r1> <c1> <r2> <c2>` | `OK QUERY <cells> <sum> <min> <max> <tokens> <toksum> <visited>` |
| `PATH` | `PATH <r> <c>` | `OK PATH <cost> <steps> <feasible>` |
| `RANK` | `RANK <k>` | `OK RANK <n> [<r> <c> <cost>]*` |
| `STATS` | `STATS` | `OK STATS turn=.. energy=.. score=.. placed=.. collected=.. visited=.. avgcost=.. maxcost=.. progress=.. status=.. undos=..` |

### INIT
Exactly three integer arguments. `scenario` in `1..5`, `rows`/`cols` in `2..20`.
Rebuilds the board, resets the player, energy, score, token counters and the
undo stack. The board starts `ACTIVE`.

### PLACE
Places a token of `value` (`1..99`) on an in-bounds, currently empty cell.
Fails with `ERR OCCUPIED` when the cell already holds a token. `placed` grows by
one; the action is undoable.

### MOVE
`dr`/`dc` are each in `-1..1` and exactly one of them is non-zero (Manhattan
step of 1). The move is rejected with `ERR ENERGY` when the current energy is
strictly less than the destination cell cost. Otherwise energy decreases by the
cell cost, the turn counter grows by one, the destination becomes visited, and a
token on the destination is collected. The action is undoable.

### UNDO
Restores the full board state captured before the most recent `PLACE` or `MOVE`.
The undo stack keeps at most 256 snapshots. An empty stack yields
`ERR UNDO_EMPTY`. `undos` counts successful undos and is itself part of the
snapshot, so undoing an action restores the counter to its pre-action value.

### QUERY
Rectangle aggregate over the inclusive box. The corners may be given in any
order; they are normalised by swapping. Reports the number of cells, the sum /
minimum / maximum of traversal costs, the number of tokens, the sum of token
values and the number of visited cells inside the box.

### PATH
Minimum-cost walk from the player's current cell to the requested cell, where
entering a cell costs that cell's traversal cost (the start cell is free).
Among equal-cost routes the one with fewer steps is chosen. `feasible` is 1 when
the path cost is within the remaining energy, else 0.

### RANK
Emits the `k` most expensive cells ordered by cost descending, then row
ascending, then column ascending. `k` is clamped to the number of cells; `k`
must be `>= 1`.

### STATS
`visited` counts visited cells, `avgcost` is the floor of the mean board cost,
`maxcost` is the largest cell cost, and `progress` is the floor percentage
`collected * 100 / placed` (`0` when nothing has been placed). `status` is
`COMPLETE` when at least one token was placed and every placed token has been
collected, otherwise `ACTIVE`.

## Error codes

`ERR ARGS` (bad arity / non-integer / stray characters), `ERR RANGE`
(out-of-bounds coordinate, dimension, scenario, value or rank),
`ERR NOINIT` (state command before a successful `INIT`), `ERR OCCUPIED`,
`ERR STEP` (not a unit Manhattan step), `ERR ENERGY`, `ERR UNDO_EMPTY`,
`ERR UNREACHABLE`, `ERR CMD` (unknown verb). All errors exit with code 0.
