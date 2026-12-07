# Build Time Estimator — Line Protocol Specification

All input is read from stdin, one command per line. Blank lines are ignored. Commands and
arguments are separated by arbitrary whitespace. Output is one line per command. Invalid
input prints `ERR <CODE>` and never terminates the process. `QUIT` or EOF exits with code 0.

## Project records
A project has an identifier and four non-negative/positive integer fields:

- `modules`: 0..10000
- `loc`: 0..100000000
- `complexity`: 1..100
- `team`: 1..256

Identifiers use only ASCII letters, digits, `_` and `-`, with at most 32 characters.

## Commands

### ADD <id> <modules> <loc> <complexity> <team>
Creates a project. Output `OK ADD <id>`.
Errors: `ERR ARG` (shape/domain), `ERR EXISTS`, `ERR FULL`.

### SET <id> <field> <value>
Updates one field. Output `OK SET <id>`.
Errors: `ERR ARG`, `ERR NOT_FOUND`.

### DEL <id>
Deletes a project. Output `OK DEL <id>`.
Errors: `ERR ARG`, `ERR NOT_FOUND`.

### EST <id>
Computes the estimate. Output:
`OK EST <id> <compile> <link> <test> <raw> <elapsed> <grade>`

The exact integer formulas are:
- `compile = loc * complexity // 50 + modules * 180 + 400`
- `link = modules * 220 + (loc // 100) * 30 + 150`
- `test = (loc * complexity) // 120 + modules * 70 + 200`
- `raw = compile + link + test`
- `elapsed = (raw + team - 1) // team`

Grade uses strict upper bounds: `FAST` if elapsed < 10000, `NORMAL` if < 60000,
`SLOW` if < 300000, otherwise `EXTREME`.

### RANK <max_total> <k>
Filters projects whose elapsed time is <= max_total, then orders by elapsed ascending,
breaking ties by identifier ascending (lexicographic), and emits at most k rows:
`OK RANK <n> <id>:<elapsed> ...`. With no rows or k = 0, output `OK RANK 0`.

### STATS
Output `OK STATS <n> <sum> <mean> <median> <min> <max> <fast> <normal> <slow> <extreme>`.
Mean and median use exact integer floor division. For an empty store all numeric fields are 0.

### UNDO
Rolls back the most recent successful ADD, SET or DEL:
`OK UNDO <ADD|SET|DEL> <id>`. Undo is not itself recorded.
Errors: `ERR NO_UNDO`, and defensive `ERR NOT_FOUND` if replay is impossible.

## Error codes
`ERR COMMAND`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR NO_UNDO`, `ERR FULL`.
