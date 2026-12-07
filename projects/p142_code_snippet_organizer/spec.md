# Code Snippet Organizer CLI

A deterministic stdin/stdout snippet catalog. Blank lines are ignored; `QUIT` or EOF exits 0.
Successful mutations print `OK ...`, read-only commands print a fixed header followed by rows,
and all validation failures print one `ERR <CODE>` line while the process continues.

## Model
A snippet has `id`, `lang`, `size` (1..100000), `score` (0..100), `uses` (initially 0), and up to
8 unique tags. IDs and tags use letters, digits, `_` or `-` (1..12 chars). Languages use the same
character set (1..10 chars). Tags are comma-separated in input; `-` means no tags. Tags are stored
in ascending order. Every successful ADD/MOD/USE/DROP records the prior catalog snapshot; at most
64 snapshots are retained.

## Commands
- `ADD <id> <lang> <size> <score> <tags>` -> `OK ADD <id> <total_count>`
- `MOD <id> <size> <score> <tags>` -> `OK MOD <id>`
- `USE <id>` -> `OK USE <id> <new_uses>`
- `DROP <id>` -> `OK DROP <id> <remaining_count>`
- `FIND <lang|*> <tag|*> <min_size> <max_size>` -> `RESULT <n>` then `SNIP <id> <lang> <size> <score> <uses> <tag_csv_or_->`
- `RANK <tag|*> <k>` -> `RANK <n>` then `POS <position> <id> <relevance> <uses>`
- `STAT` -> `STAT <count> <sum_size> <avg_size> <median_size> <sum_uses> <lang_count> <tag_count>`
- `UNDO` -> `OK UNDO <action>`; empty history -> `ERR EMPTY`

`FIND` rows sort by size ascending, then id ascending. `RANK` uses
`relevance = score*100 + uses*7 + tag_count*3 - size/10` (non-negative integer floor division),
sorted by relevance descending, size ascending, then id ascending. `STAT` averages and medians use
non-negative integer arithmetic; the median is the lower median. `k` is in 1..100.

## Errors
`ERR CMD`, `ERR SYNTAX`, `ERR ID`, `ERR LANG`, `ERR SIZE`, `ERR SCORE`, `ERR TAGS`, `ERR EXISTS`,
`ERR NOT_FOUND`, `ERR RANGE`, `ERR K`, `ERR EMPTY`. Exit status is always 0.
