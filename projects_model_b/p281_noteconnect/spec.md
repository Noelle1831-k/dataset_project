# NoteConnect CLI Specification

NoteConnect is a headless, deterministic notebook-graph engine. It reads commands
from standard input, one command per line, and writes one or more result lines to
standard output. Blank lines are ignored. `EOF`, `EXIT`, and `QUIT` terminate the
process with status 0.

## Tokens and values

All command arguments are whitespace-separated canonical tokens. Identifiers,
titles, and tags are 1-32 ASCII characters drawn from letters, digits, `_`, and `-`.
Identifiers are at most 16 characters. Numeric arguments are unsigned decimal
integers with no sign. Malformed lines produce `ERR SYNTAX`; malformed values or
out-of-range values produce `ERR BAD_ARG`.

Scores use the inclusive range 0..100. A score of 90 or more triggers the policy
alert `ALERT <id> HIGH` after a successful `ADD` or `UPDATE`.

## State

A note has an id, title, tag, integer score, and an undirected set of linked note
ids. Links are symmetric and duplicate-free. Removing a note removes its incident
links. All mutating commands (`ADD`, `LINK`, `UPDATE`, `REMOVE`) capture a full
pre-operation snapshot in the journal. `ROLLBACK` is not itself journaled.

## Commands

- `ADD <id> <title> <tag> <score>` -> `OK ADD <id>` (plus alert if score >= 90).
  Fails with `ERR EXISTS` if the id is already registered.
- `LINK <from> <to>` -> `OK LINK <from> <to>`. Fails with `ERR NOT_FOUND` when
  either endpoint is missing, `ERR BAD_ARG` for a self-link, and `ERR EXISTS`
  when the link already exists.
- `UPDATE <id> <tag> <score>` -> `OK UPDATE <id>` (plus alert if score >= 90).
  Fails with `ERR NOT_FOUND` for an unknown id.
- `REMOVE <id>` -> `OK REMOVE <id> notes=<remaining>`. Fails with
  `ERR NOT_FOUND` for an unknown id.
- `ROLLBACK <steps>` restores the state before the `steps` most recent mutations
  and discards those journal entries. It replies
  `OK ROLLBACK <steps> notes=<note-count>`. If steps exceeds the journal depth,
  the reply is `ERR RANGE` and state is unchanged.
- `CONNECT <id> <depth>` performs a breadth-first traversal from the note up to
  the inclusive depth (0..8). It prints `OK CONNECT <id>`, then
  `NETWORK nodes=<n> edges=<e>`, then one `LEVEL <d> <space-separated-ids>` line
  for each non-empty level, with ids sorted lexicographically. The start note is
  level 0. Unknown ids yield `ERR NOT_FOUND`; a depth outside 0..8 yields
  `ERR BAD_ARG`.
- `REPORT <tag|all> <min_score> <top_k>` filters notes by exact tag (or all tags)
  and minimum score, then orders matches by descending score and ascending id.
  It prints `OK REPORT count=<n>`, then
  `STATS count=<n> avg=<a> median=<m> p90=<p>`, then up to `top_k` lines of
  `TOP <id> <score> <tag>`. Statistics are integer-only: average is floor division,
  the even-count median is the floor average of the two middle values, and p90 is
  the nearest-rank value at zero-based index `((count - 1) * 90) / 100` in the
  ascending score order. `top_k` is 1..20. An empty match is valid and reports
  zero statistics.

Terminal commands do not produce output. Unknown commands produce `ERR UNKNOWN`.
Invalid input never changes state. Every error line starts with `ERR ` and every
error path exits the process with code 0.
