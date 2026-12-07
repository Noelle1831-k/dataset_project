# Melody Maker — symbolic sequencer CLI

Pure stdin -> stdout line protocol. Blank lines are ignored, `EOF` or `QUIT`
terminates with exit code 0. All state is in memory; arithmetic is integer only.

## Presets (LOAD)

| style     | tempo | pitch classes in scale        |
|-----------|-------|-------------------------------|
| RAW       | 60    | 0 1 2 3 4 5 6 7 8 9 10 11     |
| POP       | 120   | 0 2 4 5 7 9 11                |
| JAZZ      | 96    | 0 3 5 6 7 10                  |
| FOLK      | 100   | 0 2 4 7 9                     |
| CLASSICAL | 88    | 0 2 3 5 7 8 11                |

RAW is the initial preset. LOAD is an undoable mutation.

## Note model

A note event has `id` (1..15 ASCII alnum, `_` or `-`, first char alphabetic),
`pitch` (0..127), `dur` milliseconds (10..60000) and `vel` (1..127).
At most 256 events may be live at once.

`score = dur * vel + pitch * 7 + 1500` when `pitch % 12` belongs to the active
scale, otherwise `score = dur * vel + pitch * 7`.

## Commands

- `LOAD <style>` -> `OK STYLE <name> <tempo>` / `ERR NO_STYLE` / `ERR SYNTAX`
- `ADD <id> <pitch> <dur> <vel>` -> `OK ADD <id> <pos>`; errors: `ERR SYNTAX`,
  `ERR DUP_ID`, `ERR RANGE`, `ERR CAPACITY`
- `SET <id> <pitch|dur|vel> <value>` -> `OK SET <id> <field> <value>`;
  errors: `ERR NO_ID`, `ERR FIELD`, `ERR RANGE`, `ERR SYNTAX`
- `DEL <id>` -> `OK DEL <id> <pos>` / `ERR NO_ID`
- `COPY <id> <new_id>` -> `OK COPY <id> <new_id> <pos>`;
  errors: `ERR NO_ID`, `ERR DUP_ID`, `ERR CAPACITY`
- `UNDO` -> `OK UNDO <KIND> <id>` or `OK UNDO STYLE <name>` / `ERR NO_UNDO`
- `LIST [<lo> <hi>]` -> `CNT <n>` then rows `ROW <pos> <id> <pitch> <dur> <vel> <score>`;
  filtered by inclusive duration window. `ERR RANGE` when lo > hi or out of bounds.
- `RANK [<k>]` (default 3) -> `TOPK <n>` then `RK <rank> <id> <score>`;
  order: score descending, then id ascending. `ERR RANGE` for k <= 0.
- `STATS` -> `STATS cnt=<n> total=<n> mean=<n> med=<n> lo=<n> hi=<n> dist=<n> hits=<n>`
  (integer floor mean/median, `lo=-1 hi=-1` when empty)
- `QUIT` or EOF -> exit 0
- anything else -> `ERR UNKNOWN_CMD` (stays alive)

Every error line is answered with exit code 0 and leaves state untouched.
Successive invalid commands must never corrupt state; undo replays exact
inverses including deletion position and previous style.
