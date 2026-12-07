# Duplicate File Finder

## Protocol
Read whitespace-tokenized commands from stdin, one per line. Blank lines are ignored.
Unknown commands and malformed arguments print `ERR <CODE>` and keep running.

## Commands
- `ADD <id> <name> <size> <hash> <dir>`: insert a unique file (`id >= 1`, `size >= 0`).
- `UPDATE <id> <name> <size> <hash> <dir>`: replace fields of an existing file.
- `DELETE <id>`: remove an existing file.
- `UNDO`: reverse the latest mutation; `ERR EMPTY` when history is empty.
- `LIST <min> <max>`: inclusive size filter, ordered by size descending, name ascending, id ascending.
- `DUPS <content|name|size>`: duplicate groups ordered by reclaimable bytes descending, then key ascending.
- `STATS`: integer inventory and duplicate statistics.
- `QUIT`: exit success; EOF also exits success.

`ADD` with an existing id gives `ERR CONFLICT`; missing ids give `ERR NOTFOUND`.
Non-integer values give `ERR ARG`; malformed token counts give `ERR SYNTAX`; bad LIST ranges give `ERR RANGE`.
`DUPS` groups contain at least two files. Reclaim is total size minus the largest member (one copy kept).
For content duplicates the identity is `size:hash`; name and size groups use those fields.
