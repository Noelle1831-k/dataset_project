# p171 Disk Space Analyzer (Model B)

Deterministic stdin/stdout disk ledger. Blank lines are ignored; EOF, EXIT, and QUIT stop with status 0.
Sizes are non-negative integers up to 10^15. Kinds are FILE or DIR. Paths are 1..120 printable non-space bytes.

## Commands
- `ADD <path> <size> <kind>`: insert new entry; duplicate -> `ERR EXISTS`.
- `UPDATE <path> <size>`: replace size of existing entry.
- `REMOVE <path>`: remove existing entry.
- `ROLLBACK <steps>`: reverse up to `steps` mutations; none available -> `ERR EMPTY`.
- `FILTER <kind> <min_size>`: entries of kind with size >= minimum, sorted by path ascending.
- `TOP <k>`: k largest entries, size descending then path ascending.
- `REPORT`: count/total/integer mean/integer median/largest path.
- `EXIT` / `QUIT`: stop.

## Output
Successes begin `OK`. FILTER/TOP continue with `ITEM path=<p> size=<n> kind=<k>` lines.
ADD/UPDATE of entries >= 1000000 append `ALERT path=<p> threshold=1000000`.
Errors are one line: `ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`, or `ERR BOUNDS`; exit code stays 0.
