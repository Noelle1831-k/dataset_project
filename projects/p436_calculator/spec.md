# Calculator+ (p436_calculator)

Headless line-protocol integer calculator. All arithmetic is exact integer
arithmetic (no floating point). Every response line starts with `OK` or `ERR`.

## Global rules

- Blank lines and lines starting with `#` are ignored.
- `EOF` or `QUIT` terminates the engine with exit code 0.
- Variable names: `[A-Za-z][A-Za-z0-9_]{0,15}` (max 16 chars).
- Values are signed 64-bit-safe integers with `|v| <= 1000000000` (LIMIT).
- Division truncates toward zero; modulo keeps the sign of the dividend.
- Invalid input never crashes: it prints `ERR <CODE> [detail]` and continues.

## Commands

### `SET <name> <int>`
Create or overwrite a variable. Output `OK SET <name> <value>`.

### `DEL <name>`
Delete an existing variable. Output `OK DEL <name>`; unknown -> `ERR NOENT <name>`.

### `CALC <name> <op> <a> <b>`
Resolve `a`/`b` as integer literals, else as existing variables, compute and
store into `<name>` (overwrite allowed). Ops: `ADD SUB MUL DIV MOD POW PCT`
(`PCT` = `a` percent of `b`, i.e. `trunc(a*b/100)`). `POW` exponent must be
`0..12`. Output `OK CALC <name> <value>`.
Errors: `ERR ARG`, `ERR NAME`, `ERR NUM`, `ERR NOENT <tok>`, `ERR BADARG <tok>`,
`ERR DIVZERO`, `ERR RANGE`.

### `CONV <name> <from> <to> <int>`
Unit conversion between units of the same dimension, result stored in `<name>`.
Length (base mm): `mm 1, cm 10, m 1000, km 1000000, in 254, ft 3048`.
Mass (base mg): `mg 1, g 1000, kg 1000000, lb 453592, oz 28350`.
Time (base ms): `ms 1, s 1000, min 60000, h 3600000`.
`result = trunc(value * from / to)`. Output `OK CONV <name> <result>`.
Errors: `ERR UNIT <u>`, `ERR DIM`, `ERR RANGE`, `ERR NUM`.

### `HIST [n]`
Print `OK HIST <count>` then `count` lines `#<seq> <detail>`, oldest first.
`n` limits the output to the last `n` entries. Details:
`SET <name> <v>`, `DEL <name> <v>`, `CALC <name> <op> <a> <b> <r>`,
`CONV <name> <from> <to> <v> <r>`.

### `UNDO`
Roll back the most recent state change (its variable value, or re-insert a
deleted one). Output `OK UNDO <kind> <name>`; empty log -> `ERR EMPTY`.

### `STATS [k]`
Print `OK STATS <count> <sum> <min> <max> <mean> <median>` (mean/median
truncated toward zero; empty store -> `0 0 0 0 0 0`). With `k` in `0..100`,
additionally print `R <pos> <name> <value>` for the top-`k` values sorted by
value descending then name ascending (`pos` starts at 1).
