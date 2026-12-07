# File Size Analyzer (Model B)

Line protocol over stdin/stdout. Blank lines are ignored; `EXIT`, `QUIT` or EOF stop with code 0.
Numbers are unsigned decimal integers. Errors print `ERR <CODE>` and never change state.

## Commands
- `REGISTER <id> <path> <size> <category>` -> `OK REGISTER id=<id>`; duplicates `ERR EXISTS`.
- `UPDATE <id> <size> <category>` -> `OK UPDATE id=<id>`; missing `ERR NOT_FOUND`.
- `REMOVE <id>` -> `OK REMOVE id=<id>`; missing `ERR NOT_FOUND`.
- `FILTER <category|*> <min> <max>` -> header `FILTER count=<n>` then rows `ROW id=.. path=.. size=.. category=..`, sorted size desc then id asc.
- `LEADERBOARD <k>` -> header `LEADERBOARD count=<n>` then `RANK=<r> id=.. path=.. size=.. category=..`.
- `REPORT` -> `REPORT count=.. total=.. mean=.. median=.. p90=.. max=..` using exact integer floor arithmetic.
- `ROLLBACK <steps>` -> `ROLLBACK count=<actual>`; reverts successful mutations in reverse order, capped by available history.

Bounds: id 1..999999, size 0..2147483647, k 1..100, rollback 0..10000, category `[a-z][a-z0-9_]*`, path nonempty token up to 64 chars. Codes: SYNTAX, ARG, EXISTS, NOT_FOUND.
