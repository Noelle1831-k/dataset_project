# Financial Document Manager

A deterministic stdin/stdout catalog for financial documents. The fixed compliance
reference date is `20260101`. Dates use `YYYYMMDD`; amounts are non-negative integer
cents in `[0, 1000000000]`. IDs are 1..12 alphanumeric/underscore characters, tags
are 1..16 alphanumeric/underscore characters.

## Commands

- `ADD <id> <type> <amount> <due> <tag>` creates a document.
- `UPDATE <id> <amount> <due> <tag>` changes mutable fields.
- `DELETE <id>` removes a document.
- `UNDO` restores the state before the most recent successful mutation.
- `LIST <type|ALL> <status|ALL>` lists by ascending ID.
- `TOP <k> <type|ALL>` ranks by amount descending, due date ascending, ID ascending.
- `STATS <type|ALL>` reports count, total, mean, median, active, expired, max, min.

Types are `INVOICE`, `RECEIPT`, `PAYMENT`, and `TAX`. A document is `ACTIVE` when
its due date is on or after the reference date and `EXPIRED` otherwise. All dates are
validated as real Gregorian calendar dates.

## Output and errors

Successful mutations print `OK <COMMAND> <id>` and undo prints
`OK UNDO <label> <id>`. List commands print a count header followed by rows:
`DOC <id> <type> <amount> <due> <tag> <status>`. Statistics print one integer line:
`STATS <count> <total> <mean> <median> <active> <expired> <max> <min>`.
Errors are `ERR SYNTAX`, `ERR ARG`, `ERR CMD`, `ERR DUP`, `ERR NOTFOUND`, or
`ERR EMPTY`; they never change state and never terminate the session. Blank lines are
ignored. `QUIT` and end-of-file exit with status 0.
