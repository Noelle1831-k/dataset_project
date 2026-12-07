# Scientific Calculator (Model-B)

Integer-first, deterministic stdin/stdout calculator ledger.

## State
Variables form a name -> integer map. Evaluations form an insertion-indexed
record store. Mutating commands capture a full snapshot, enabling rollback.

## Commands
- `SET <name> <value>` define or replace an integer variable.
- `EVAL <id> <expression...>` evaluate an integer expression and store it.
- `INSPECT <id>` show the normalized expression, value and magnitude band.
- `FILTER [min=<n>] [max=<n>] [band=ZERO|SMALL|MEDIUM|LARGE]` sorted by value/id.
- `LEADERBOARD <k>` largest values first, ties by ascending id.
- `ROLLBACK <n>` restore the state before the last n mutations.
- `REPORT` integer statistics: count, mean, median, min, max, spread.
- `EXIT` or `QUIT` finishes with status 0; EOF does the same.

## Expression language
Numbers, variables, parentheses, unary `+/-`, binary `+ - * / % ^`.
Functions: `abs`, `sqrt`, `min(a,b)`, `max(a,b)`, `pow(a,b)`, `sin(deg)`,
`cos(deg)`, `log(x)` (floor base 10), `exp(x)` (2**x). Trigonometry is
reported in millionths (scale 1e6) using a deterministic integer series.
Division truncates toward zero; remainders follow that quotient.

## Bounds and errors
Every value stays in +/-1000000000000. Errors are single `ERR <CODE>` lines
(SYNTAX, ARG, DUP, NOT_FOUND, RANGE, MATH, EMPTY, UNKNOWN) with exit code 0.
