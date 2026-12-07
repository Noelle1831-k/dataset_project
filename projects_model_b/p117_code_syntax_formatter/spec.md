# Code Syntax Formatter — Model B

## Protocol

Read one command per line from stdin. Blank lines are ignored. Every command is a
whitespace-separated table name followed by `key=value` arguments. Unknown syntax
prints `ERR SYNTAX`; domain failures print `ERR <CODE>`. Invalid input never stops
the engine, and every process exits with status 0 on `EOF`, `EXIT` or `QUIT`.

## Commands

- `REGISTER id=<id> lang=<py|js|cpp|c> indent=<2..8> code=<compact-source>`
  Adds a raw document at revision 1.
- `UPDATE id=<id> [code=<source>] [indent=<2..8>]` Edits a stored document.
- `FORMAT id=<id>` Formats braces/semicolons with the document indent, computes
  an integer style score, assigns `CLEAN` (80+), `WARN` (50+) or `COMPLEX`, and
  prints the rendered document between `BEGIN`/`END` markers.
- `REMOVE id=<id>` Removes the current document but retains its journal.
- `ROLLBACK id=<id> [steps=<1..8>]` Restores a prior snapshot, including a
  removed document.
- `LEADERBOARD [limit=<1..10>] [lang=<lang>] [grade=<grade>]` Lists highest
  scores first, then ascending id, and prints mean/median/max rollups.
- `EXIT` or `QUIT` Leaves the session.

## Formatting and scoring

Compact source uses `{`, `}`, `;` and optional text. One statement or brace is
placed per output line. Configuration keywords receive a separating space before
`(` and closing braces joined to an immediately following `else`. The score is
`100 - 3*(lines-1) - 5*max_depth - len(code)//20`, clamped to `0..100`. All
arithmetic and tie-breaking use integers only.

## Error codes

`SYNTAX`, `UNKNOWN_CMD`, `ARG`, `EXISTS`, `NOT_FOUND`, `RANGE`.
