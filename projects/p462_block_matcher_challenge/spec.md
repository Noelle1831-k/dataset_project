# Block Matcher Challenge

A deterministic, stdin-to-stdout match-three simulation. The engine owns one
board at a time. Colors are integers `0..4`. Blank input lines are ignored.

## Commands

- `INIT rows cols moves level seed`
  Creates a fresh board. Rows and columns must be 3..12, moves 1..999,
  level 1..9, seed 0..99999. The target score is `200 + level * 100`.
  Initial colors are generated row-major with a 16-bit LCG. The state starts
  at `(seed*131 + level*17 + 24601) % 32768`; for each cell it becomes
  `(state*1103 + 12345) % 32768` and the color is `state % 5`. If that color
  would complete a horizontal or vertical run of three already placed cells,
  it is advanced by one modulo 5, repeating up to five times.
  Output: `OK INIT rows=<r> cols=<c> moves=<m> level=<l> target=<t>`.
- `SWAP r1 c1 r2 c2`
  Requires an active game and two orthogonally adjacent in-bounds cells.
  If the exchange does not make a match, it is reversed, counted as invalid,
  and answered with `ERR NO_MATCH`. A successful swap consumes one move,
  resolves every cascade, and outputs
  `OK SWAP gain=<g> score=<s> moves=<m> combo=<c> cleared=<n>`.
- `UNDO`
  Restores the complete state before the most recent successful swap,
  including the board, counters, score, cascades and status.
  Output: `OK UNDO score=<s> moves=<m> cleared=<n>`.
- `CELL r c`
  Outputs `CELL <r> <c> <color>`, or `ERR BOUNDS`.
- `STATE`
  Outputs `STATE rows=.. cols=.. moves=.. level=.. score=.. cleared=..
  target=.. maxcombo=.. status=ACTIVE|WON|LOST`.
- `STATS`
  Outputs cumulative counters and an integer floor average:
  `STATS swaps=<total> valid=<n> invalid=<n> cleared=<n> maxcombo=<n>
  avg=<floor(score/valid)> colors=0:<n>,1:<n>,2:<n>,3:<n>,4:<n>`.
- `RANK k`
  Sorts successful cascade records by gain descending, combo descending,
  cleared descending, then move ascending. `k` is 1..100. Output is either
  `RANK 0` or `RANK <count> <move>:<combo>:<cleared>:<gain> ...`.
- `QUIT`
  Prints `BYE` and exits. End of file exits silently.

## Match and cascade rules

A horizontal or vertical run of three or more equal colors is a match. All
cells in every run are removed together. For cascade number `combo` (starting
at 1), the gain is `removed * 10 * combo`. After removal, blocks fall down in
each column. Empty cells are filled from the top using
`(seed + 7*fill_id + 3*r + 5*c + 2*level) % 5`, where `fill_id` starts at 1
and increases once per generated cell. Resolve again until no match remains
(maximum 64 cascade rounds). A game is WON when the score reaches the target
score; otherwise it is LOST when moves reach zero. Swaps on a WON or LOST
board answer `ERR GAME_OVER`.

## Errors

All errors are `ERR <CODE>` on stdout with exit code 0:
`ERR NO_STATE`, `ERR ARGS`, `ERR NOT_INT`, `ERR RANGE`, `ERR BOUNDS`,
`ERR NOT_ADJACENT`, `ERR NO_MATCH`, `ERR GAME_OVER`, `ERR NO_UNDO`,
`ERR RANK_K`, `ERR UNKNOWN`.

`RANK` with no successful swaps is valid and prints `RANK 0`.
