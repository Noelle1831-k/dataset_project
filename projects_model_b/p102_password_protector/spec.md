# Password Protector (Model B)

Headless line protocol vault-metadata engine. Input is stdin, one command per
line; blank lines are ignored; EOF, `EXIT`, or `QUIT` terminates with status 0.
All numeric values are non-negative scaled integers. Output is deterministic.

## Language and storage model
Passwords are never stored or printed. A record stores an account label, the
counts of four character classes, a rotation age, a derived strength score
(0..10000), a derived status, a version, and an active flag. Counts must sum to
a total length from 1 through 255.

## Commands
- `REGISTER id=<s> service=<s> upper=<n> lower=<n> digits=<n> symbols=<n> age=<n>`
  creates an active record. IDs must be unique among active records.
- `UPDATE id=<s> [service=..] [upper=..] [lower=..] [digits=..] [symbols=..] [age=..]`
  revalidates the complete composition and increments the version.
- `REMOVE id=<s>` archives an active record.
- `ROLLBACK n=<steps>` undoes the most recent mutations, newest first.
- `FILTER [id=..] [service=..] [status=..] [min=..] [max=..]` lists matches by ID.
- `LEADERBOARD [k=<n>] [min=<n>] [status=<..>]` ranks by score descending,
  age ascending, then ID ascending.
- `REPORT` prints active counts and integer statistical rollups.

Syntax, argument, range, duplicate, missing-record, and empty-history failures
emit `ERR <CODE>` and never change state. Unknown commands emit `ERR UNKNOWN`.
Every command returns exit code 0; malformed input is recovered per line.
