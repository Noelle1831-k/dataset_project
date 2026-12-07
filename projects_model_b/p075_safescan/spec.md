# SafeScan — headless scan ledger (Model-B)

Line protocol: one command per line, `stdin` -> `stdout`, exit 0 on `EOF`/`EXIT`/`QUIT`.
Blank lines are ignored. Every rejected input prints a single `ERR <CODE>` line and keeps
the process alive. All arithmetic is exact integer arithmetic; no floats are used.

## Model

A scan record is `id, path, size_kb (1..1048576), risk (0..10000 basis points),
quarantine (0/1)`. `status` is derived from risk so the sweep boundaries are fixed:

| condition | status |
|---|---|
| risk <= 3000 | `CLEAN` |
| 3001 <= risk <= 7000 | `SUSPECT` |
| risk >= 7001 | `INFECTED` |

`digest` is a 6-digit lowercase hex fingerprint of `(path, size_kb)` captured at
`REGISTER` time and re-derived on demand. A record whose stored digest no longer
matches its current `(path, size_kb)` reports `drift=1` (file-integrity checker).
`quarantine` is only allowed on `INFECTED` records; it masks the record in `FILTER`
unless the filter target is `QUARANTINED`.

Journal depth is capped at 32 snapshots, registry capacity is 64 records.

## Commands

- `REGISTER <id> <path> <size_kb> <risk>` — create a record. `id` is 1..16 alnum
  characters and unique, `path` is 1..48 printable non-space characters,
  `size_kb` 1..1048576, `risk` 0..10000.
  - ok: `OK REGISTER <id> <status>`
- `UPDATE <id> <field> <value>` — field in `size|risk|path|quarantine`.
  - ok: `OK UPDATE <id> <field> <value> <status>`
- `REMOVE <id>` — delete; ok: `OK REMOVE <id>`
- `ROLLBACK <n>` — restore state to n mutations back (1..depth).
  - ok: `OK ROLLBACK <n> restored=<m> depth=<d>`
- `FILTER <mode> <value>` — mode in `status|minrisk|maxrisk|minsize|path`
  (path = case-sensitive substring). Order: risk desc, size desc, id asc.
  - ok: `<id> <status> <risk> <size_kb> <path>` per record, or `EMPTY`
- `LEADERBOARD <k>` — top k (1..64) by risk desc, size desc, id asc.
  - ok: `<rank> <id> <risk> <status>`
- `REPORT` — `count=`, `clean=/suspect=/infected=/quarantined=`, `meanrisk=`
  (floor), `medianrisk=` (lower median), `p90risk=` (index `(9*(n-1))//10` of the
  ascending array), `maxrisk=`, `outliers=` (risk >= 9000), `drifted=`.
- `INSPECT <id>` — `id= path= size= risk= status= quarantine= digest= drift=`
- `EXIT` / `QUIT`

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR BOUNDS`, `ERR DUP`, `ERR NOTFOUND`, `ERR NOCHANGE`,
`ERR QUARANTINE`, `ERR JOURNAL`, `ERR LIMIT`, `ERR EMPTY`, `ERR UNKNOWN`.

`ERR EMPTY` is emitted only for an empty registry query result; an empty registry
`REPORT` prints zeroed counters instead.
