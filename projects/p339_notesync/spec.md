# NoteSync+ — headless sync engine specification

Line protocol on stdin/stdout. One command per line, tokens separated by spaces/tabs.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0. Unknown or
invalid commands print a single `ERR <CODE>` line (exit code stays 0).

## State

* Notes: `id` (1..16 chars, letters/digits/`_`/`-`), `title` (1..24 printable
  token chars), `body` (1..64 printable token chars), `tag` (1..16 chars,
  letters/digits/`_`/`-`), `rev` (starts at 1), `mod_seq` (global mutation stamp),
  version list (sequence number + body snapshot), `vnext`.
* Devices: name (1..16 chars) -> sync cursor (last global sequence stamped as seen).
* Global sequence `seq` increments on every accepted CREATE/EDIT/TAG/RESTORE.
* Counters: create/edit/tag/del/restore/sync-calls/synced-note-changes.

Caps: version snapshots per note = 8 (oldest dropped), undo depth = 32 (oldest
dropped), notes = 512, devices = 128.

## Commands

* `CREATE <id> <title> <body> <tag>` -> `OK CREATE <id> <rev=1>`; ERR EXISTS if id
  known; ERR ARG for arity/token errors.
* `EDIT <id> <body>` -> `OK EDIT <id> <newrev>`. The accepted body is appended to
  the note's version trail; ERR NOTFOUND when id missing.
* `TAG <id> <tag>` -> `OK TAG <id> <newrev>`; bumps rev and mod_seq, no version entry.
* `DEL <id>` -> `OK DEL <id>`; removes note from the live notebook.
* `SYNC <device>` -> for every live note with `mod_seq > cursor`, ordered by
  `mod_seq` ascending then `id` ascending, print `SYNC <id> <rev>`; then
  `SYNC END <count>`. Cursor is raised to the global `seq` afterwards. First use
  of a device registers it.
* `HIST <id>` -> `VER <seq> <body>` for each archived version in ascending order,
  then `HIST <id> <count>`; ERR NOTFOUND if id missing.
* `RESTORE <id> <seq>` -> `OK RESTORE <id> <newrev>`; the restored body becomes
  current and is appended to the trail; ERR NOTFOUND / ERR NOVER.
* `UNDO` -> restores the state captured before the most recent accepted mutation
  (`OK UNDO <live-note-count>`); ERR NOUNDO when the stack is empty.
* `RANK <tag|*> <k>` -> notes filtered by exact tag (or all), scored as
  `rev*50 + len(body)*2 + len(tag)*5 + len(versions)*7`, sorted by score descending
  then id ascending, first `k` printed as `RANK <pos> <id> <score>` then
  `RANK END <n>`. Empty filter -> `RANK EMPTY`. ERR ARG for bad k/tag.
* `STATS` -> seven lines then `STATS END`:
  `STATS notes <live>`, `STATS revs <sum rev>`, `STATS meanrev <sum//live>`,
  `STATS medrev <lower median>`, `STATS tag <most frequent tag or ->`,
  `STATS devices <n>`, `STATS synced <synced-note-changes>`. Tag tie -> lexicographic
  smallest; median of an even count is the lower of the two middle values.

All arithmetic is exact integer arithmetic; means use floor division on
non-negative values. `k` is a non-negative ASCII decimal integer <= 1000000.
