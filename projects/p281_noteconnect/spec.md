# NoteConnect CLI specification

NoteConnect is a deterministic, line-oriented notebook graph engine. It reads commands
from standard input and writes results to standard output. Blank lines are ignored.
`QUIT` or end-of-file terminates with exit status 0. Invalid input never terminates the
process; it prints an `ERR <CODE>` line and the next command is still processed.

## Notes and links

A note is `(id, title, tag, score)`. IDs are decimal integers in `1..1000000000` and
must be unique. Titles and tags are 1..32 characters from `A-Z a-z 0-9 _ - .` with no
whitespace. Scores are decimal integers in `-1000..1000`. The notebook holds at most
200 notes and 4000 undirected links. A link connects two distinct existing notes. The
graph is simple: at most one link per unordered pair. Neighbour lists are kept in
ascending ID order.

All mutating commands are recorded in a last-in-first-out undo history.
`UNDO` reverses the most recent mutation exactly.

## Mutations

- `ADD <id> <title> <tag> <score>` adds a note. Output `OK ADD <id>`.
- `UPDATE <id> <title> <tag> <score>` replaces a note's fields. Output `OK UPDATE <id>`.
- `DELETE <id>` removes the note and all incident links. Output `OK DELETE <id> <links>`.
- `LINK <a> <b>` adds an undirected link. Output `OK LINK <a> <b>`.
- `UNLINK <a> <b>` removes a link. Output `OK UNLINK <a> <b>`.
- `UNDO` reverses the latest mutation. Output `OK UNDO <COMMAND> <args>`.

## Queries

- `QUERY NOTE <id>` prints:
  `NOTE <id> <title> <tag> <score> <degree>` and
  `NBRS <count> <ids...>` (only `NBRS 0` when isolated).
- `QUERY LIST <tag|*>` lists matching notes as `LIST <count>` followed by
  `ITEM <id> <title> <tag> <score> <degree>`. Ordering is score descending,
  degree descending, then ID ascending.
- `QUERY RANK <k>` uses the same ordering and emits `RANK <count>` followed by
  `ITEM` lines. `k` is positive; if larger than the notebook it is clamped.
- `QUERY PATH <a> <b>` emits `PATH <hops> <node-count> <ids...>` using a
  shortest path and deterministic ascending-neighbour BFS. If no path exists:
  `PATH -1 0`. For the same endpoint: `PATH 0 1 <id>`.
- `QUERY SUGGEST <id> <k>` recommends unlinked notes. Affinity is
  `3 * shared_neighbours + 5 * same_tag`. Emit `SUGGEST <count>` then
  `SUGGEST-ITEM <id> <title> <tag> <score> <degree> <affinity>`, ordered by
  affinity descending then ID ascending, at most `k` rows.
- `QUERY STATS` emits:
  `STATS <notes> <links> <components> <avg-score> <max-degree> <isolated> <density-ppm>`.
  Average score truncates toward zero. Density is
  `floor(2000000*links / (notes*(notes-1)))` for at least two notes, else 0.

## Error codes

`ERR SYNTAX`, `ERR UNKNOWN`, `ERR ID`, `ERR TITLE`, `ERR TAG`, `ERR SCORE`,
`ERR RANGE`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR SELF`, `ERR LINK_EXISTS`,
`ERR NO_LINK`, `ERR EMPTY_HISTORY`, `ERR FULL`.
