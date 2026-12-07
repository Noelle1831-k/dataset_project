# Picture Perfect — Tile Assembly Engine

Line protocol on stdin/stdout. Blank lines are ignored. `QUIT` or EOF exits 0.
Every invalid input prints `ERR <CODE>` and keeps the engine alive.

## State
- board: rows R, cols C (1..12). At most R*C pieces may exist.
- piece: id (ASCII [A-Za-z0-9_], 1..12 chars, unique), target row/col,
  base rotation b (0..3), current rotation rot (0..3), tone 0..99,
  and placed coordinates (pr,pc) or (-1,-1) when unplaced.
- one piece per slot. History stack of reversible actions.

## Commands
- `INIT <rows> <cols>` — reset the whole engine, clear pieces/history. Output `OK INIT <rows> <cols>`.
- `ADD <id> <trow> <tcol> <rot> <tone>` — create an unplaced piece.
  `OK ADD <id>`. Errors: NO_BOARD, DUP_ID, RANGE, FULL, ARGS.
- `PLACE <id> <row> <col>` — occupy a slot (moving the piece if already placed).
  `OK PLACE <id> <row> <col>`. Errors: NO_BOARD, NO_PIECE, RANGE, SLOT_TAKEN, ARGS.
- `TURN <id> <q>` — rotate by signed quarter turns q in [-3,3], modulo 4.
  `OK TURN <id> <rot>`. Errors: NO_BOARD, NO_PIECE, RANGE, ARGS.
- `REMOVE <id>` — delete the piece entirely (slot freed). `OK REMOVE <id>`.
  Errors: NO_BOARD, NO_PIECE, ARGS.
- `UNDO <n>` — roll back up to n actions (n>=1). `OK UNDO <k>` where k is the
  number actually reversed. Errors: NO_BOARD, RANGE, NO_HISTORY, ARGS.
- `FIT <id>` — fitness of one piece. `FIT <id> <fit>`. Errors: NO_BOARD, NO_PIECE, ARGS.
- `EVAL` — `EVAL <total> <placed> <correct> <best>`; total = sum of placed fitness.
- `LIST <ALL|PLACED|UNPLACED>` — pieces sorted by id:
  `PIECE <id> <trow> <tcol> <base> <rot> <tone> <pr> <pc>` then `END <count>`.
  Errors: NO_BOARD, MODE, ARGS.
- `QUERY TONE <lo> <hi>` — pieces with lo<=tone<=hi, sorted by id; PIECE lines + `END <count>`.
  `QUERY ROW <r>` — pieces whose target row is r, sorted by id; PIECE lines + `END <count>`.
  `QUERY FIT <min>` — pieces with fitness>=min; `PIECE <id> <fit>` sorted fit desc, id asc; `END <count>`.
  `QUERY SLOT <r> <c>` — `SLOT <r> <c> <id|->`.
  Errors: NO_BOARD, MODE, RANGE, ARGS.
- `RANK <k>` — all pieces by fitness desc, id asc, at most k:
  `RANK <i> <id> <fit>` (i starts at 1) then `END <count>`. Errors: NO_BOARD, RANGE, ARGS.
- `STATS` — `STATS pieces=<n> placed=<n> correct=<n> avg=<n> median=<n> best=<n> worst=<n>`,
  `EDGES pairs=<n> same=<n> near=<n>`, `ROT <c0> <c1> <c2> <c3>`, `END`.

## Fitness (all integers, clamped at 0)
Unplaced: 0. Placed: `40 - 8*(|pr-trow| + |pc-tcol|)`, clamped to >=0,
plus 20 when rot == base, plus for each orthogonally adjacent placed piece
(other than itself): +10 if tones equal, +4 if 1 <= |tone diff| <= 5.
Max per piece is 100. `correct` = placed pieces with exact row/col AND rot == base.
`avg` = floor(total/placed) or 0; `median` = lower median of placed fitness values.
`EDGES` scans only right/down neighbours of placed pieces.

## Determinism
All values are integers, no clocks, no randomness. Sorting is total:
fitness desc then ASCII id ascending. Errors never abort the process.
