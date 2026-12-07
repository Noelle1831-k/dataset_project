# Code Style Checker

The engine accepts a line protocol on standard input and emits one deterministic response line
per command. Blank lines are ignored, `QUIT` and end-of-input exit successfully. Files are
identified by an id of up to 32 letters, digits, `_` or `-`.

## Metrics
Each tracked source record stores `lang`, `loc` (1..100000), `indent` (0..16), `depth` (0..50),
`docs` (0..100 percent), and `unused` (0..99).

## Style score
The score starts at 100 and uses exact integer deductions:

- indentation penalty: 12 when `indent` is neither 2 nor 4;
- documentation penalty: 18 when `docs < 10`;
- nesting penalty: `min(24, max(0, depth - 4) * 6)`;
- unused-variable penalty: `min(24, unused * 4)`;
- score is clamped to 0..100.

Issue count is the number of triggered categories (indentation, documentation, nesting,
unused). Grade is `A` for 90+, `B` for 75..89, `C` for 60..74 and `D` below 60.

## Commands
- `ADD id lang loc indent depth docs unused` -> `OK ADD id`
- `UPDATE id loc indent depth docs unused` -> `OK UPDATE id`
- `DEL id` -> `OK DEL id`
- `CHECK id` -> `CHECK id score grade issues`
- `RANK lang|* k min_score` -> `RANK n` then `ITEM id score grade` rows
- `STATS lang|*` -> `STATS n avg median min max flagged`
- `UNDO` -> `OK UNDO id`

Ranking orders by score descending, then id ascending, and returns at most `k` records.
`STATS` uses integer floor mean and the lower median. All mutating commands are undoable once
each through a bounded history stack.

## Errors
Malformed command words/arity produce `ERR PARSE`; out-of-domain values or bad language
produce `ERR ARG`; duplicate ids `ERR DUP`; absent ids `ERR NOTFOUND`; empty undo history
`ERR EMPTY`; capacity exhaustion `ERR CAP`. Errors are written to stdout and still exit 0.
