# Jigsaw Mania — CLI Engine Specification

Deterministic, turn-based jigsaw puzzle simulation. Pure stdin -> stdout line protocol.

## State model

- A board of `rows * cols` slots. Each slot holds either empty (`.` / id 0) or a piece id.
- Each piece has: `id` (1..N), `row`, `col` (its home/target slot), `rot` (0|90|180|270),
  `locked` (0|1), `placed` (slot index or -1).
- `INIT rows cols` builds an empty board of N = rows*cols pieces, all unplaced, rot 0.
- A piece is *correct* when it is placed at its home slot AND rot == 0.
- A piece is *placed-but-misrotated* when at home slot with rot != 0.

## Commands

1. `INIT <rows> <cols>` — 1..40 each; N = rows*cols; resets history. Output `OK INIT <n>`.
2. `PLACE <id> <r> <c> <rot>` — place piece at slot; rot in {0,90,180,270};
   slot must be in range. If slot occupied by a different piece -> `ERR OCCUPIED`.
   Idempotent re-place of same piece moves it (frees old slot). Output
   `OK PLACE <id> <r> <c> <rot>` or `ERR ...`.
3. `ROTATE <id> <delta>` — delta in {90,180,270, -90, -180, -270}; rotates piece
   modulo 360 (normalized 0..270). Output `OK ROTATE <id> <rot>`.
4. `HINT <id>` — reveals whether piece is home-correct: `OK HINT <id> <0|1>` where
   1 means correct (home && rot 0 && placed). Pushes to history.
5. `UNDO <k>` — reverts the last k mutating actions (PLACE/ROTATE/HINT); k>=1.
   `OK UNDO <reverted>` where reverted <= k and <= available.
6. `STATE` — prints `BOARD rows cols`, then rows lines of whitespace-free tokens
   (`.` for empty, else piece id), then `PLACED p correct n`.
7. `QUERY <kind> <arg>` — kinds:
   - `SLOT <r> <c>`: `OK QUERY SLOT <r> <c> <id|.>`
   - `PIECE <id>`: `OK QUERY PIECE <id> <r> <c> <rot> <placed|-1>`
   - `CORRECT`: `OK QUERY CORRECT <count>`
   - `EMPTY`: `OK QUERY EMPTY <count>`
   - `ROW <r>`: `OK QUERY ROW <r> <filled>/<cols>`
8. `STATS` — aggregate: `STATS placed=<p> correct=<c> empty=<e> rot=<sum> best=<id|0>`
   where `best` = highest-id correct piece (0 if none), then
   `EFF <permille>` = 10000 * correct // max(1, placed), then
   `RANK <top5 ids>` of correct pieces sorted by id desc (space separated, `-` if none).
9. `QUIT` / EOF — exit 0.

## Errors (always exit 0, printed on stdout)

`ERR BADCMD`, `ERR ARGS`, `ERR RANGE`, `ERR NOINIT`, `ERR UNKNOWN_ID`,
`ERR OCCUPIED`, `ERR ROT`, `ERR STATE` (double INIT is allowed and resets).

Negative numbers: rejected as `ERR RANGE` where a non-negative is required.

## Scoring

`EFF` uses integer floor division on non-negative values only: `(10000*correct)//den`.
Ties in RANK broken by descending id. No floats anywhere.

## History semantics

Each successful PLACE/ROTATE/HINT records an inverse action. UNDO replays inverses
in LIFO order. A failed command records nothing. INIT clears history.
`OK UNDO <n>` reports how many actions were actually reverted.
