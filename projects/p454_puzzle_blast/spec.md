# Puzzle Blast CLI Specification

## Protocol
The engine reads newline-delimited commands from standard input. Blank lines are ignored. Unknown commands produce `ERR UNKNOWN`. Every rejected operation prints exactly one `ERR <CODE>` line and does not mutate the game. `QUIT` or end of input exits with status 0.

Coordinates are zero-based. A move swaps two orthogonally adjacent cells. A valid move must create at least one horizontal or vertical run of three or more equal colors.

## Initialization
`INIT n colors moves target`

`3 <= n <= 9`, `3 <= colors <= 6`, `1 <= moves <= 200`, `1 <= target <= 100000`.
An initially stable board is generated deterministically. For every cell in row-major order:

```
base = (r * 17 + c * 31 + r * c * 7 + 5) % colors
while placing base creates a run of three with cells above or to the left:
    base = (base + 1) % colors
```

Success: `OK INIT n=<n> colors=<colors> moves=<moves> target=<target>`.
Invalid argument count, non-integer values or out-of-domain values: `ERR INIT_ARGS`.

## MOVE
`MOVE r1 c1 r2 c2`

Validation order: active initialized game, exactly four integers, in bounds, Manhattan distance exactly one. A pending successful swap is checked for a match. If no run is formed the board is restored and `ERR NO_MATCH` is printed.

Resolution performs cascades. For each cascade number starting at one:
collect the union of every horizontal and vertical run of length at least three, add `10 * block_count * cascade` to the score, clear those blocks, collapse survivors downward per column, and refill the top of each column. Refills use a fixed 31-bit LCG:

```
state = (state * 1103515245 + 12345) & 0x7fffffff
color = (state >> 16) % colors
```

The initial state is `20260101`; the state advances once per new block. Continue while matches exist, with a safety bound of 50 cascades.

One move is consumed and `moves_used` increments. Success prints:
`MOVE ok score=<score> moves=<remaining> cleared=<blocks> combo=<cascades>`
If score reaches the target, level increases, target doubles, 20 bonus moves are added and `LEVEL level=<l> target=<t> moves=<m>` is printed. If no moves remain afterwards, status becomes OVER and `OVER` is printed.

Errors: `ERR ARGS`, `ERR NO_GAME`, `ERR BAD_CELL`, `ERR NOT_ADJ`, `ERR GAME_OVER`, `ERR NO_MATCH`.

## UNDO
Restores the complete state before the most recent successful MOVE, including board, score, counters, level and target. `UNDO ok score=<s> moves=<m>`.
`ERR NO_UNDO` when empty; `ERR NO_GAME` before INIT.

## STATE
`STATE level=<l> score=<s> moves=<m> target=<t> colors=<k> n=<n> combo=<c> status=<PLAY|OVER>`

## QUERY
- `QUERY ROW r` -> `ROW r v0 v1 ...`
- `QUERY COL c` -> `COL c v0 v1 ...`
- `QUERY CELL r c` -> `CELL r c value`
- `QUERY COUNT color` -> `COUNT color count`
- `QUERY FIND color` -> `FIND color count` followed by one `F r c` line for each matching cell in row-major order.

Errors: `ERR NO_GAME`, `ERR ARGS`, `ERR BAD_CELL`, `ERR BAD_COLOR`.

## BEST
`BEST [k]` evaluates every adjacent right/down swap without retaining it. Gain is `10 * matched_blocks` for the immediate match union. Results rank by gain descending, then r1, c1, r2, c2 ascending. Default k is 3 and k must be in `1..10`.
First line `BEST <number-returned>`, then `B r1 c1 r2 c2 gain` per result in rank order.

## STATS
`STATS score=<s> cleared=<c> moves_used=<u> total=<n*n> mean=<floor mean color>`
followed by `C <color> <count>` for each color in ascending order. Mean is integer floor division, or zero for an empty board.
