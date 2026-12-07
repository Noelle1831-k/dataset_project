# Code Complexity Analyzer — CLI Protocol (v2.0)

Deterministic, integer-only line protocol engine. Reads commands from stdin, writes
results to stdout. Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Every invalid input prints one `ERR <CODE>` line and keeps the process alive.

## Metrics (exact integer arithmetic)

For a snippet with `branches`, `loops`, `depth`, `dupes` (percent 0..100) and `loc`:

    cyclomatic = 1 + branches + loops
    penalty    = depth * depth
    score      = 10 * cyclomatic + 4 * penalty + dupes

Grade thresholds (checked top down):

    CRITICAL  score >= 150
    HIGH      score >= 90
    MEDIUM    score >= 50
    LOW       score >= 20
    SIMPLE    otherwise

Refactor hints, emitted in this fixed order and joined with `+` (or `NONE`):

    SPLIT_FUNCTIONS   cyclomatic >= 12
    REDUCE_NESTING    depth >= 4
    EXTRACT_HELPERS   dupes >= 25
    LIMIT_LOOPS       loops >= 4
    MODULARIZE        loc >= 400

## Commands

| Command | Success output |
|---|---|
| `ADD <id> <name> <loc> <branches> <loops> <depth> <dupes>` | `OK ADD <id> <score> <grade>` |
| `UPDATE <id> <field> <value>` (field = loc\|branches\|loops\|depth\|dupes) | `OK UPDATE <id> <score> <grade>` |
| `DEL <id>` | `OK DEL <id>` |
| `COMPUTE <id>` | `COMPLEX <id> <cyclomatic> <loc> <depth> <dupes> <score> <grade> <hints>` |
| `TOP <k>` | `TOP <n>` then `<rank> <id> <score> <grade>` (score desc, id asc) |
| `QUERY <minScore> <maxDepth>` | `QUERY <n>` then `<id> <score> <grade> <depth>` (id asc; score >= minScore and depth <= maxDepth) |
| `STATS` | `STATS <n>`, `AVG <floor mean>`, `MEDIAN <floor median>`, `MAX <score> <id>` (`-` when empty), `GCOUNT <simple> <low> <medium> <high> <critical>` |
| `UNDO` | `OK UNDO <id>` (reverts the most recent successful mutation) |

## Validation rules

* `id`: 1..32 chars from `[A-Za-z0-9_-]`; `name`: 1..40 chars from `[A-Za-z0-9_.-]`.
* Numeric ranges: `loc` 1..100000, `branches` 0..10000, `loops` 0..10000,
  `depth` 0..200, `dupes` 0..100, `k` 1..10000, `minScore` 0..1000000,
  `maxDepth` 0..1000.
* Integer tokens accept an optional `+`/`-` sign followed by 1..9 digits; anything
  else is a syntax error, and out-of-range values (including negative results) are
  `ERR RANGE`.
* Validation order: argument count, id syntax, field name, value syntax/range,
  then existence.

## Error codes

`ERR BAD_ARGS`, `ERR BAD_ID`, `ERR DUPLICATE_ID`, `ERR NOT_FOUND`,
`ERR BAD_FIELD`, `ERR RANGE`, `ERR NO_HISTORY`, `ERR UNKNOWN`.

## Undo semantics

Every successful `ADD`/`UPDATE`/`DEL` pushes one inverse action onto a bounded
history stack of depth 512 (oldest entries dropped when full). `UNDO` applies the
inverse (re-insert the removed snippet, restore the previous field value, or delete
the freshly added snippet) and prints `OK UNDO <id>`. An empty stack prints
`ERR NO_HISTORY`.
