# Folder Size Analyzer — line protocol spec

A flat folder tree is maintained in memory. Each folder record stores its own
`size` (bytes) and `files` count; reporting rolls descendant totals upward.
All arithmetic is integer only. Input is read line by line from stdin; blank
lines are ignored, `QUIT` (or end of input) exits with status 0.

## Commands

| command | form | success output |
|---|---|---|
| `ADD` | `ADD <id> <parent> <name> <size> <files>` | `OK ADD <id> <path>` |
| `UPD` | `UPD <id> <size> <files>` | `OK UPD <id> <total_size>` |
| `DEL` | `DEL <id>` | `OK DEL <id> <removed>` |
| `UNDO` | `UNDO` | `OK UNDO <KIND> <count>` |
| `STAT` | `STAT <id>` | `OK <id> <path> <own> <files> <total> <total_files> <depth> <children> <descendants>` |
| `TOP` | `TOP <k>` | `OK <n>` then `n` lines `<id> <path> <total> <total_files>` |
| `RANGE` | `RANGE <lo> <hi>` | `OK <n>` then `n` lines `<id> <path> <own> <files>` |
| `AGG` | `AGG` | `OK <count> <total_own> <mean> <median> <max> <min> <outliers>` |

`<parent>` is a folder id, or `-` for a root folder. `0` is also accepted as
"no parent" only through `-`; the literal `0` is rejected. Folder ids are
positive integers `1..1000000`; sizes and file counts are integers `0..2000000000`.
Names are 1..64 printable ASCII characters without `/` or whitespace.

## Semantics

* Path of a root folder is `/name`; a child path is `parent_path + "/" + name`.
  Paths must be unique. Ids must be unique. Capacity is 512 live folders.
* `depth` starts at 1 for root folders and grows by one per level.
  `descendants` counts every live folder below the queried folder; `children`
  counts direct children only.
* `total` = own size + own sizes of all live descendants (same for files).
* `DEL` removes the folder and its whole subtree, reporting how many records
  were removed. `UNDO` restores exactly the last mutation (ADD, UPD or DEL)
  and is a no-op-free stack with depth 64 (oldest entries drop first).
* `TOP` ranks by `total` descending, then path ascending, and emits at most `k`.
* `RANGE` selects folders whose **own** size is in `[lo, hi]` inclusive, ordered
  by own size descending, then path ascending.
* `AGG` reports over own sizes: count, sum, integer mean (floor), integer
  median (floor of the two central values' half-sum for even counts), maximum,
  minimum and outlier count (`size > 2 * mean`).

## Errors (stdout, exit code 0)

`ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND`, `ERR DUP_ID`, `ERR DUP_PATH`,
`ERR PARENT`, `ERR RANGE` (lo > hi), `ERR LIMIT` (capacity reached),
`ERR EMPTY` (undo with no history), `ERR CMD` (unknown command).
