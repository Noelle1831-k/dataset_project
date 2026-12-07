# Financial Document Manager (Model B)

Line-oriented stdin/stdout engine. Blank lines are ignored. `EXIT` and `QUIT` end the
session with exit code 0. All numeric fields are non-negative integers; arithmetic is
exact and no wall clock is consulted. A document's `retention` is an offset in days.

## Commands

- `REGISTER <id> <category> <amount> <retention> <security>`
  Creates a document at version 1. Ids are 1..16 characters from `[a-z0-9_-]`,
  categories are 1..12 characters from `[a-z0-9]`. Amount is 0..1000000000000,
  retention 0..36500, security 1..5.
- `UPDATE <id> <amount> <retention> <security>`
  Replaces the three mutable attributes and increments the version.
- `REMOVE <id>` deletes an existing document.
- `ROLLBACK <steps>` restores registry snapshots taken before mutations; restores at
  most `steps` snapshots and reports how many were applied.
- `INSPECT <id>` prints the canonical document record.
- `FILTER <category|*> <min_amount> <max_amount> <min_security> <sort> <limit>`
  Sorts by `amount_desc`, `amount_asc`, `security_desc`, or `id_asc`, breaking every
  tie by id ascending. Limit 0 means no limit; otherwise 1..100.
- `REPORT <day> <top_k>` evaluates retention: `retention < day` is expired,
  `retention == day` is due, otherwise active. Category totals cover active and due
  records. Reports deterministic integer mean/median/p90 statistics.

## Output

Successful mutations begin with `OK`; inspection with `DOC`; filter with a `FILTER`
count followed by `ROW` lines; reports with `REPORT`, optional `CATEGORY` lines, and
one `STAT` line. Every invalid command prints one `ERR <CODE>` line and processing
continues. Never crashes: argument, range, duplicate, missing-id, and empty-history
conditions all use documented error codes.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`, `ERR RANGE`.
