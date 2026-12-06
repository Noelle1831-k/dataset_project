# NoteArchiver CLI specification

All input is read from standard input, one command per line. Blank lines are ignored.
Every command prints exactly one result line unless noted otherwise. Invalid input never
terminates the process: it prints `ERR <CODE>` and processing continues. `EOF` and `QUIT`
terminate with exit code 0.

Commands use whitespace-separated tokens. Commands are uppercase. Note ids are positive
decimal integers at most 1,000,000,000. Notebook names and tags match `[A-Za-z0-9_-]{1,20}`.
Scores are integers in the inclusive range 0..100. A note stores at most four distinct tags.

## Commands

- `ADD <note_id> <notebook> <score> <tag>` creates an active note with one tag.
  The notebook is implicitly created by its first note.
- `ARCH <note_id>` moves an active note to the archived set.
- `REST <note_id>` restores an archived note to the active set.
- `TAG <note_id> <tag>` adds one distinct tag to a note, up to four tags total.
- `SEARCH <tag> <min_score>` lists archived notes carrying the tag whose score is at
  least `min_score`, ranked by score descending and then id ascending. Output is
  `OK <count>` followed by one `N <id> <score> <notebook>` line per match.
- `STATS <notebook>` prints integer statistics for notes in that notebook:
  `OK total=<n> arch=<n> active=<n> avg=<floor mean> max=<maximum or 0> tags=<distinct tags>`.
  A notebook with no notes reports all zeroes.
- `UNDO` restores the state before the most recent successful mutation. Up to 32 snapshots
  are retained; `UNDO` itself is not undoable. Empty history reports `ERR EMPTY_HISTORY`.

Creation, archiving, restoration, and tagging commands report `OK <COMMAND> ...`.
Successful `ARCH` prints `OK ARCH <id>`, `REST` prints `OK REST <id>`, `TAG` prints
`OK TAG <id> <tag>`, and `ADD` prints `OK ADD <id>`.

## Error codes

`ERR CMD` unknown command; `ERR ARGS` wrong arity; `ERR INT` malformed/out-of-range id
syntax; `ERR NAME` malformed notebook or tag; `ERR RANGE` score/minimum outside 0..100;
`ERR DUP_ID` duplicate note id; `ERR NO_ID` missing note; `ERR STATE` wrong archive state;
`ERR DUP_TAG` tag already attached; `ERR TAG_LIMIT` note already has four tags;
`ERR FULL` note capacity exhausted; `ERR EMPTY_HISTORY` no undo snapshot remains.
