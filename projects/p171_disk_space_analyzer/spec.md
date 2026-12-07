# Disk Space Analyzer (line protocol)

Each stdin line is one command; blank lines are ignored; `QUIT` or EOF exits 0.
All sizes are integer kilobytes (0..1,000,000,000). Output is deterministic.

## Entities
An entry has: auto id (>=1), name, size, dir. Names and dirs match
`[A-Za-z0-9._-]{1,32}` / `{1,24}`. `(dir, name)` is unique. Capacity 500 entries.

## Commands
- `ADD <name> <size> <dir>` -> `OK <id>`; duplicate (dir,name) -> `ERR DUPLICATE`; full -> `ERR LIMIT`.
- `UPD <id> <size>` -> `OK <id> <size>`; unknown id -> `ERR NOTFOUND`.
- `DEL <id>` -> `OK <id>`; unknown id -> `ERR NOTFOUND`.
- `UNDO [n]` (default 1) -> `OK <applied>`; nothing to undo -> `ERR NOTHING`.
- `LIST <dir|*> <min_kb>` -> `OK <count>` then rows `id name size dir`,
  sorted size desc, then name asc, then id asc; filter `size >= min_kb`.
- `TOP <k>` -> `OK <count>` then rows `rank id name size dir` (rank from 1),
  same ordering as LIST, count = min(k, entries).
- `STATS` -> `OK <total> <count> <max> <mean> <median> <unique_dirs>`
  where mean and median use floor division over non-negative integers.
- `DIRS` -> `OK <n>` then `dir count total avg` sorted total desc, then dir asc.

## Errors (stdout, exit 0)
`ERR SYNTAX` bad token count/unknown command, `ERR ARG` bad integer/name/out of range,
`ERR NOTFOUND`, `ERR DUPLICATE`, `ERR LIMIT`, `ERR NOTHING`.

## Undo semantics
ADD is undone by removing the entry (and reclaiming the last id); DEL is undone by
restoring the old id/name/size/dir; UPD is undone by restoring the previous size.
Undo replays the most recent operations first.
