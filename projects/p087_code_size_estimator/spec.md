# Code Size Estimator -- Protocol Specification

The engine tracks synthetic source files and estimates project scale in lines of code.
All arithmetic is integer-only. Every command emits exactly one line.

## Entities

A file record has: `id` (token, 1..24 chars of `[A-Za-z0-9_.-]`), `lang` in
`py|js|cpp|c`, `kind` in `core|util|test`, and integers `loc` (1..20000),
`blank` (0..20000), `comment` (0..20000), `cplx` (0..5000).
Invariant: `blank + comment <= loc`. Derived `code = loc - blank - comment`.
Store capacity is 200 records; ids are unique.

## Commands

| Command | Success output |
|---|---|
| `ADD <id> <lang> <kind> <loc> <blank> <comment> <cplx>` | `OK ADD <id>` |
| `SET <id> <field> <value>` (field: lang/kind/loc/blank/comment/cplx) | `OK SET <id> <field> <value>` |
| `DEL <id>` | `OK DEL <id>` |
| `LIST [lang] [kind]` (`*` wildcard, default `*`) | `OK LIST <count> <id...>` |
| `RANK <k> <metric>` (k 1..50; metric loc/code/blank/comment/cplx/density/risk) | `OK RANK <count> <id>:<value>...` |
| `STATS [lang] [kind]` | `OK STATS files=.. loc=.. code=.. blank=.. comment=.. cplx=.. mean=.. median=.. max=.. outliers=..` |
| `BATCH BEGIN\|COMMIT\|ROLLBACK` | `OK BATCH BEGIN` / `OK BATCH COMMIT <n>` / `OK BATCH ROLLBACK <n>` |
| `UNDO [n]` / `REDO [n]` (n 1..100, default 1) | `OK UNDO <n>` / `OK REDO <n>` |
| `HISTORY` | `OK HISTORY undo=<n> redo=<n> last=<label>` |

`density = code * 10000 / loc`, `risk = cplx * 100 / loc` (floor).
`RANK`: metric descending, then id ascending. `k` beyond record count returns all.
`STATS`: filtered set; `mean` is floor of total code over files, `median` is the
lower median of code lines (sorted), `max` is maximum code lines, `outliers`
counts files whose code lines exceed the mean. Empty set reports zeros.
`BATCH`: mutations apply eagerly; COMMIT records one undoable frame with the
operation count; ROLLBACK restores the state at BEGIN. Nested BEGIN, or
UNDO/REDO during a batch, is an error.
`UNDO`/`REDO` operate on recorded frames; a new mutation clears the redo branch.
`HISTORY` reports frame depths and the last recorded label (`NONE` initially or
after a rollback with no frames).

## Errors (stdout `ERR <CODE>`, exit 0)

`CMD` unknown command, `ARGS` bad arity/syntax, `RANGE` numeric bound or invariant
violation, `ID` malformed id token, `DUP_ID`, `NO_ID`, `ENUM` unknown language,
kind, metric or field value, `FIELD`, `CAP` store full, `BATCH` batch conflict,
`NO_BATCH`, `NO_UNDO`, `NO_REDO`.

Blank lines are ignored; `QUIT` or EOF terminates with exit code 0.
