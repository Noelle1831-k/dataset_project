# Secret Note Keeper (Model-B)

A line-oriented, deterministic notebook manager. Every note body is rendered as a
Caesar-style cipher (`a-z`/`A-Z` shift 13, digits shift 5). State changes are
journaled and can be rolled back. All arithmetic uses integers only.

## Protocol

Input is read from stdin, one command per line. Blank lines are ignored.
`EXIT` and `QUIT` stop the engine; EOF also exits successfully. Errors are
reported as `ERR <CODE>` and never change state unless the command is valid.
All commands and tokens are case-sensitive.

### ADD id notebook title body priority
Creates a note. `id` is 1..99999999, `notebook`/`title`/`body` are non-empty
tokens (<= 16/24/40 bytes), and `priority` is 0..100.
Success: `OK id=<id> notebook=<nb> title=<title> priority=<p> rev=1`.

### EDIT id title body priority
Replaces the editable fields, increments `rev`, and journals the old snapshot.
Success: `OK id=<id> priority=<p> rev=<rev>`.

### DELETE id
Removes an existing note and journals its snapshot.
Success: `OK id=<id> deleted=1`.

### UNDO steps
Replays the latest `steps` journal entries in reverse order (1..1000).
Success: `OK undone=<steps> size=<remaining_notes>`.
If more entries are requested than exist: `ERR EMPTY`.

### FIND notebook min_priority sort limit
`notebook` is a name or `*`; `min_priority` is 0..100; `sort` is `id` (asc),
`priority` (desc, id asc) or `title` (asc, id asc); `limit` is 1..100.
Each result: `NOTE id=<id> notebook=<nb> title=<title> priority=<p> rev=<rev>`.
If none: `NONE`; otherwise final line `COUNT n=<shown>`.

### SHOW id
Success: `NOTE id=<id> notebook=<nb> title=<title> priority=<p> rev=<rev>
body=<cipher> checksum=<sum-of-cipher-byte-values>`.
Missing id: `ERR NOT_FOUND`.

### REPORT notebook limit
Stats cover every matching note, while ranks are limited. The median of an
even-sized set is the floor of the two middle priorities. Output:
`STATS count=<n> avg=<floor mean> median=<m> min=<lo> max=<hi> spread=<hi-lo>`
then up to `limit` lines `RANK rank=<r> id=<id> priority=<p> title=<title>`.
If no notes match, the stats line uses zeroes and `NONE` follows.

## Errors
`ERR BAD_ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`, `ERR RANGE`.
Invalid syntax never terminates the process. Exit status is 0 for every input.
