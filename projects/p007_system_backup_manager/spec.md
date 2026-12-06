# System Backup Manager (CLI spec)

Line protocol on stdin, one command per line, tokens split on whitespace.
Blank lines ignored. `QUIT` or EOF ends the session with exit 0.
Every malformed or invalid line prints exactly `ERR <CODE>` on stdout and the session continues.

## State
A single backup vault holds volumes (named storage nodes). Each volume has an id, a name,
human size `size` (bytes), compression flag `comp` (0/1), and a list of snapshots.
Volumes are created with `CREATE`. Each snapshot records its kind (`full` or `incr`), the
source volume size at capture time, an explicit logical item count, and a parent index
(previous snapshot in that volume, or -1 for none).

Incremental capture cost (exact integers, `//` is floor division on non-negative numbers):
- `logical = items`
- `stored  = (logical * (100 - ratio)) // 100` where `ratio = 35` if volume comp=1 else `0`
- `savings = logical - stored`

Knowledge formula for restore cost of snapshot `k` in a volume with full/incr chain:
`cost = logical_of_k + sum of stored costs of all *incr* snapshots after the last full at or before k that are also at or before k` (that is, its delta plus later deltas, capped at the next full).
Precisely: walking backwards from `k` while kind is `incr`, adding stored of each visited incr, and adding logical of the terminating full (or of the oldest incr if no full exists).

Commands:

1. `CREATE <name> <size> <comp>` — id auto-assigned `V1..`, sizes `0..1000000000`, comp in `{0,1}`.
   Errors: `ERR ARGS` (wrong count), `ERR RANGE` (size/comp out of range), `ERR DUP` (name exists).
2. `BACKUP <vid> <items>` — capture a snapshot on volume `<vid>`; kind is `full` if the volume has
   no snapshots yet else `incr`. `items` in `0..2000000000`. Errors: `ERR ARGS`, `ERR NOTFOUND`, `ERR RANGE`.
3. `SNAP <vid> <kind> <items>` — explicitly capture `full` or `incr` (`incr` forbidden on a volume with no
   prior full -> `ERR STATE`). Errors: `ERR ARGS`, `ERR NOTFOUND`, `ERR KIND`, `ERR RANGE`, `ERR STATE`.
4. `RESTORE <vid> <sid>` — simulate restore of snapshot `sid` (1-based per volume index): prints
   `RESTORE <vid> S<sid> cost=<cost> kind=<kind> ok=<1|0>` where `ok=1` iff stored bytes of `sid` are
   not zero OR the snapshot is a full, and checksum `<ck>`: `ck = (cost * 31 + logical) % 1000003`.
   Errors: `ERR ARGS`, `ERR NOTFOUND`, `ERR SNAP`.
5. `UNDO` — roll back the most recent mutating command (CREATE, BACKUP, SNAP). Prints `UNDO ok` or `UNDO empty`.
6. `LIST <vid> <limit>` — prints `LIST <vid> n=<count> total=<sum logical>` then up to `limit` (1..50)
   most recent snapshots newest-first: `  S<sid> kind=<kind> stored=<savings saved?>` lines showing
   `stored=<stored>` and `  saving=<savings>`. Errors: `ERR ARGS`, `ERR NOTFOUND`, `ERR RANGE`.
7. `STATS` — prints `STATS volumes=<n> snaps=<total> logical=<sum> stored=<sum> best=<vid|->`.
   `best` is the volume id with maximum total savings; ties broken by ascending volume id.

Numeric output is plain decimal integers only (no floating point).
