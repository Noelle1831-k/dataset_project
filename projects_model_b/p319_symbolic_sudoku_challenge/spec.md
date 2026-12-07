# Symbolic Sudoku Challenge (Model B)

Pure stdin/stdout engine. Commands are case-insensitive and use `KEY=VALUE` arguments.
Commands: `INIT [DIFFICULTY=EASY|MEDIUM|HARD]`, `PLACE R= C= V=`, `REMOVE R= C=`,
`HINT`, `UNDO [N=]`, `CHECK`, `STATS`, `QUIT`/`EXIT`.
Rows, columns and symbols use 1..9. Givens are immutable. Any malformed command prints
one `ERR CODE` line and processing continues. EXIT/QUIT/EOF exits with status 0.
State is a 9x9 grid; row, column and box duplicates are conflicts. Hints select the empty
cell with the fewest legal candidates (row-major tie-break) and report its smallest value.
All scoring and candidate arithmetic use non-negative integers for cross-language parity.
