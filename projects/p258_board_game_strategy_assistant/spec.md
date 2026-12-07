# Board Game Strategy Assistant

A deterministic stdin/stdout board-race engine. The board has 24 circular tiles.
Each player starts at position 0 with 20 energy and 0 score. Commands are
case-insensitive; blank lines are ignored. `QUIT` or EOF exits with status 0.
Every invalid command prints exactly one `ERR ...` line and keeps state.

## Board tables

Tile score: `6 -2 3 0 8 -4 5 1 -6 7 2 -1 9 -3 4 6 -5 10 0 3 -7 5 2 8`

Tile energy: `2 4 -1 0 -4 3 -2 1 5 -3 2 -1 -5 2 0 -2 4 -4 1 -1 6 -2 2 -5`

## Commands

- `INIT n target`: reset the game with `n` players (1..6) and target score
  (10..500). Players are P1..Pn. Prints `OK INIT players=<n> target=<t>`.
- `MOVE pid steps invest`: require a known player, steps 1..6 and invest 0..10,
  and at least `steps + invest` energy. Move `steps` tiles, wrap once at 24,
  gain the destination tile score plus `2 * invest` plus 10 for a lap, pay
  `steps + invest` energy and add destination tile energy. Energy is floored at
  zero. Move count and lap count increase. Prints
  `OK MOVE pid from to gain lap energy score`.
- `DROP pid`: remove a player. Prints `OK DROP pid`.
- `STRAT pid`: simulate every affordable `(steps, invest)` pair. Prefer one
  that reaches target, then larger projected score, then larger energy, then
  smaller steps and smaller invest. Prints
  `TIP pid steps invest projectedScore projectedEnergy code`, where code is
  WAIT, FINISH, LAP, RISK, BONUS or BUILD.
- `UNDO`: restore the state before the latest MOVE or DROP. Prints
  `OK UNDO ACTION`. With no snapshot prints `ERR NO_HISTORY`.
- `QUERY ALL`: print `BOARD count target` then ranked player rows.
  `QUERY pid`: print one `PLAYER ...` row. `QUERY SCORE min`: print
  `RESULT count` and rows with score >= min. `QUERY TOP k`: print the first k
  ranked rows under `RESULT count`. Rows are
  `P id pos energy score laps moves`; ranking is score descending, id ascending.
- `STATS`: print
  `STATS count target leader best sum avg median energy completed`.
  `median` is the lower median; `avg` is floor integer division;
  `completed` counts scores >= target and `leader` is 0 when empty.

## Errors

`ERR ARG` for malformed or out-of-range arguments, `ERR NO_GAME`,
`ERR NO_PLAYER`, `ERR RESOURCE`, `ERR NO_HISTORY`, or `ERR UNKNOWN`.
