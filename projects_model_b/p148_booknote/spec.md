# BookNote protocol

Read one command per stdin line, ignoring blank lines and lines whose first
non-space byte is `#`. Commands and keys are case-insensitive; values are
single whitespace-free tokens. `EXIT` or `QUIT` stops with status zero. EOF
also stops. Every successful command prints one or more canonical lines; any
invalid input prints exactly `ERR <CODE>` and processing continues.

## Commands

`REGISTER id=B1 title=t author=a pages=120 [topic=ref]`
: Inserts a book. IDs start with `B`; pages are 1..5000. Prints
  `OK REGISTER id=... pages=...`.

`NOTE id=N1 book=B1 chapter=3 text=token [kind=note|highlight] [weight=1..5]`
: Adds a note. The chapter must fit the book. Text length is 1..120. Prints
  `OK NOTE id=... book=... chapter=... chars=... weight=...`.

`UPDATE id=... [title|author|topic|pages]` or note fields
`[text|chapter|kind|weight]`
: Replaces one or more mutable fields atomically. Book fields and note fields
  cannot mix. Book pages cannot shrink below an existing chapter. Prints
  `OK UPDATE id=... kind=book|note`.

`REMOVE id=...`
: Removes a note, or a book that has no notes. Prints
  `OK REMOVE id=... kind=book|note`.

`SEARCH [book=B1] [chapter_min=N] [chapter_max=N] [kind=...] [q=token]
[sort=id|chapter|chars|weight] [order=asc|desc] [limit=1..100]`
: Filters notes. Sorting is primary-field then ascending id. Prints
  `SEARCH count=<matches> shown=<rows>`, then
  `SNOTE id=... book=... chapter=... kind=... chars=... weight=...`.

`REPORT [book=B1] [mode=summary|leaderboard] [limit=1..50]`
: A book report is `REPORT book=... pages=... notes=... chars=...
highlights=... avg_chars=... weighted_chars=... avg_weight_bp=... score=...
max_chapter=...`; the global summary replaces the prefix fields with
`books`, `top_book`, and `top_score`. Leaderboard prints
`LEADERBOARD count=...` and `RANK rank=... id=... score=... notes=... chars=...`,
ordered by score descending and id ascending.

`ROLLBACK [steps=1..100]`
: Atomically replays inverse journal entries for successful mutations and
  prints `OK ROLLBACK steps=... depth=... books=... notes=...`.

## Exact arithmetic
`chars` is the token length. `weighted_chars = sum(weight*chars)`. A book's
`score = weighted_chars*10000/pages` using non-negative integer floored
division. Averages are floored integer divisions by note count; empty
averages are zero. Basis points use 10000. Global `top_book` is the highest
`(score, -id)` selection, or `NONE`.

## Codes
`SYNTAX`, `UNKNOWN_COMMAND`, `ARG`, `RANGE`, `EXISTS`, `NOT_FOUND`, `NO_BOOK`,
`HAS_NOTES`, `EMPTY_JOURNAL`.
