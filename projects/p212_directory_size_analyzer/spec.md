# p212_directory_size_analyzer — CLI contract

Line protocol on stdin, one reply block per command on stdout, exit code 0 on
`QUIT` or EOF. Blank lines are ignored. Every rejected input prints exactly one
`ERR <CODE>` line and keeps the engine running.

## Commands

| Command | Form | Success output |
| --- | --- | --- |
| ADD | `ADD id name bytes owner depth` | `OK ADDED <id>` |
| UPDATE | `UPDATE id bytes` | `OK UPDATED <id> <old> <new>` |
| DEL | `DEL id` | `OK DELETED <id>` |
| PURGE | `PURGE owner` | `OK PURGED <owner> <n>` |
| UNDO | `UNDO` | `OK UNDO <KIND> ...` (see below) |
| QUERY | `QUERY min max owner` | `OK QUERY <n>` + n lines `DIR id name bytes owner depth` |
| TOP | `TOP k` | `OK TOP <n>` + n lines `RANK r id name bytes` |
| STATS | `STATS` | `OK STATS count total mean median max min outliers maxdepth` |

## Domain rules

* `id` canonical decimal integer, `1 .. 1e9`; duplicate -> `ERR DUP_ID`.
* `bytes` canonical decimal integer, `0 .. 1e12`; total never exceeds 5.12e14.
* `depth` canonical decimal integer, `0 .. 32`.
* `name` 1..32 chars, `owner` 1..24 chars, alphabet `[A-Za-z0-9_.-]`.
* Capacity `512` directories; history depth `64` (oldest action is dropped).
* `UNDO` kinds: `ADD id`, `UPDATE id bytes`, `DEL id bytes`, `PURGE owner n`.
* `QUERY` filters `min <= bytes <= max` (both inclusive) and matches owner when
  the owner token is not `*`; rows are ordered by ascending `id`.
* `TOP` orders by `bytes` descending, then `name` ascending, then `id` ascending;
  `k` must be `1 .. 1e9`, result count is `min(k, count)`.
* `STATS` mean and median are floor-averaged integers; an outlier is a
  directory whose size is strictly greater than `2 * mean`.
* Undo of `ADD` removes the record, undo of `DEL`/`PURGE` restores the exact
  snapshots, undo of `UPDATE` restores the previous byte count.
