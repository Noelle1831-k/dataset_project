# Folder Size Analyzer (Model-B)

Headless stdin -> stdout protocol. One command per line, blank lines ignored,
`EXIT` / `QUIT` / EOF terminates with status 0. All arithmetic is exact integer
(bytes, file counts, basis points). Invalid input always prints an `ERR ...`
line and keeps the session alive.

## Grammar

```
LINE := COMMAND (SP KEY "=" VALUE)*
```

Keys are lowercase `[a-z_]+`; values contain no whitespace; a repeated key or
malformed token yields `ERR SYNTAX`. Unknown commands yield `ERR UNKNOWN_CMD`.
Scalar decoders reject empty strings, signs, and non-ASCII digits.

Limits: folder id length 1..40 over `[A-Za-z0-9_-./]`; size `0..10^12`;
files `0..10^9`; registry capacity 256 entries; journal capacity 2048 records;
`ROLLBACK` accepts `1 <= n <= journal_len`.

Folder ids are unique. `parent` is either `ROOT` or an existing folder id; the
parent chain must not cycle. Registering/updating a folder never moves it.

## Commands

| Command | Arguments | Success output |
|---|---|---|
| `REGISTER` | `id size files [parent=ROOT]` | `OK REGISTER id=<id> size=<n> files=<n> total=<count>` |
| `UPDATE` | `id size files` | `OK UPDATE id=<id> size=<n> files=<n> total=<count>` |
| `REMOVE` | `id` | `OK REMOVE id=<id> remaining=<count>` |
| `ROLLBACK` | `n` | `OK ROLLBACK reverted=<k> journal=<remaining>` |
| `FILTER` | `[parent=ROOT] [min=0] [max=10^12]` | `OK FILTER matched=<n>` + detail lines |
| `LEADERBOARD` | `[k=10]` | `OK LEADERBOARD k=<k> returned=<r>` + rank lines |
| `REPORT` | none | `OK REPORT count=... bytes=... files=... mean_bytes=... median_bytes=... max_id=... max_bytes=... big=<n>` |
| `INSPECT` | `id` | `OK INSPECT id=... size=... files=... parent=... children=... child_bytes=... depth=...` |

Detail line: `F id=<id> size=<n> files=<n> parent=<parent>`.
Rank line: `L rank=<r> id=<id> size=<n> files=<n> share_bp=<0..10000>`.
Direct children only for `INSPECT`; its `depth` is 0 for ROOT children.

`FILTER`: inclusive `min`/`max`; omitting `parent` scans every folder, `parent=ROOT`
selects root-level folders (the ROOT parent marker renders as `ROOT`). Order: size descending, files descending,
id ascending (bytewise).

`LEADERBOARD`: all folders, same ordering; `share_bp = floor(size * 10000 /
total_bytes)` and `0` when the total is zero; default `k=10`, range `1..256`.

`REPORT`: `bytes`/`files` are totals; `mean_bytes = floor(bytes / count)`;
`median_bytes` is the element at index `(count-1)//2` of ascending sizes
(lower median); `max_id` follows size descending then id ascending; `big` counts
folders with size `>= 1048576`. Empty registry yields
`count=0 bytes=0 files=0 mean_bytes=0 median_bytes=0 max_id=- max_bytes=0 big=0`.

`ROLLBACK n`: undo the last `n` mutations (one journal record per successful
REGISTER/UPDATE/REMOVE). RESTORE is exact: REGISTER -> delete, UPDATE -> restore
prior size/files (parent unchanged), REMOVE -> re-insert the entry. Records are
consumed, never replayed twice. Reverting beyond the journal length is
`ERR BAD_ARG`; `n=0` is invalid.

## Error codes

`ERR UNKNOWN_CMD`, `ERR SYNTAX`, `ERR BAD_ARG`, `ERR NOT_FOUND`, `ERR EXISTS`,
`ERR CYCLE`, `ERR CAPACITY`.

Validation order per line: command recognition, token syntax, required keys,
scalar decoding/bounds, then domain lookup. On failure the offending mutation
is not applied and nothing is journaled.

## Examples

```
REGISTER id=media size=4096 files=12
REGISTER id=media/raw size=2048 files=3 parent=media
FILTER parent=media min=0
REPORT
ROLLBACK n=1
EXIT
```
