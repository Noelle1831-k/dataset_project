# Block Matcher Challenge — CLI specification

This is a deterministic, turn-based block-matching puzzle. A square board is
filled with integer colors. Adjacent blocks may be swapped; any horizontal or
vertical run of three or more equal colors clears, the board collapses, and
refill colors come from a documented seeded integer stream. Cascades score
progressively more and stop when the board has no run of three.

## Protocol

Input is one command per line, `COMMAND key=value ...`, read from stdin.
Blank lines are ignored. Commands are case-insensitive; keys and values are
case-sensitive. `EXIT` (alias `QUIT`) and EOF terminate with status `0`.
Invalid input prints one `ERR <CODE>` line, leaves the game unchanged, and
does not terminate the process.

## Commands

- `INIT size=<3..9> colors=<2..6> moves=<1..99> target=<1..999> seed=<0..65535>`
  resets the game and prints `OK INIT size=... colors=... moves=... target=... seed=...`.
- `SWAP r1=<row> c1=<col> r2=<row> c2=<col>` swaps two orthogonally adjacent
  cells. The swap must create a match; otherwise it is rejected without
  consuming a move. Successful moves decrement `moves_left`, resolve all
  cascades, and print one `OK SWAP` summary.
- `UNDO` restores the state before the most recent successful swap and prints
  `OK UNDO ...`; it has no effect after the journal is empty.
- `FILTER color=<0..colors-1>` prints row-major coordinates of that color.
- `HISTORY` prints the number of journal entries and the last move summary.
- `REPORT` prints a state summary with integer statistical rollups.
- `EXIT` (or `QUIT`) prints `OK BYE` and exits.

## Matching, gravity and scoring

A match is any maximal horizontal or vertical run of at least three equal
colors. All matched cells are cleared simultaneously. Each cleared cell earns
`10 * combo` points, where `combo` starts at one for each successful swap and
increments once per cascade. Removed cells collapse downward column by column,
then empty cells are filled from the top row downward, left-to-right, using the
game's random stream. The initial board is stabilized without scoring.

`status` is `ACTIVE`, `WON` after cumulative cleared cells reach `target`, or
`LOST` when no moves remain and the target is unmet.

## Random stream

All generated colors use a portable 16-bit stream: state starts at `seed` and
each draw performs `state = (state * 75 + 74) % 65537`; a color is
`state % colors`. No wall clock or operating-system randomness is used.

## Error codes

`ERR ARGS`, `ERR RANGE`, `ERR NO_GAME`, `ERR GAME_OVER`, `ERR BOUNDS`,
`ERR ADJACENCY`, `ERR NO_MATCH`, `ERR UNDO_EMPTY`, `ERR COLOR`, `ERR UNKNOWN`.
