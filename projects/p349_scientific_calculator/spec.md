# Scientific Calculator CLI

The engine reads one command per line from stdin until EOF or `QUIT`. Blank lines are ignored.
All values are signed 64-bit-safe integers in the range `[-1000000000, 1000000000]`.
Integer division truncates toward zero; remainder has the dividend's sign. Malformed input prints
an `ERR <CODE>` line and the process continues.

## Commands

- `SET <name> <expression>`: create or replace a variable. Prints `OK <name> <value>`.
- `DEL <name>`: remove a variable. Prints `OK <name>` or `ERR UNKNOWN`.
- `GET <name>`: prints `VALUE <name> <value>`.
- `EVAL <expression>`: evaluate without storing. Prints `RESULT <value>`.
- `STATS`: prints `STATS count=<n> sum=<s> min=<m> max=<x> mean=<m>` (mean truncates toward zero).
- `TOP <k>`: prints `TOP <returned>`, then `RANK <position> <name> <value>` lines ordered by
  value descending and name ascending.
- `UNDO`: revert the most recent SET or DEL. EVAL does not mutate state.

## Expressions

Grammar supports integer literals, variable names, `+ - * / % ^`, parentheses, and unary signs.
`^` is right-associative. Functions (case-insensitive) are `ABS`, `SQRT`, `SIN`, `COS`, `TAN`,
  `LOG` (floor log base 2), and `EXP` (floor(1000 * e^x), 0 <= x <= 20). Trigonometry uses degrees
  and returns thousandths. `SIN`, `COS` and `TAN` use a deterministic integer approximation.

## Error codes

`BAD_NAME`, `BAD_ARGS`, `BAD_EXPR`, `UNKNOWN`, `DIV_ZERO`, `DOMAIN`, `OVERFLOW`, `CAPACITY`,
`EMPTY`, `NO_HISTORY`, `BAD_ARG`.
