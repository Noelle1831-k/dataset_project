# Bookshelf Manager CLI Specification

## Protocol

The engine reads whitespace-separated commands from stdin, one per line, and
writes deterministic lines to stdout. Blank lines are ignored. `QUIT` and EOF
terminate with exit code 0. Every command token is case-sensitive. Invalid
input prints `ERR <CODE>` and does not change state; the process continues.

Identifiers and shelf names are 1..24 characters built from ASCII letters,
digits, `_`, and `-`. Titles use the remaining tokens joined by one space and
must contain 1..80 characters. Integers use unsigned decimal digits (no sign);
out-of-range values are rejected.

## State

* Shelf: unique name, capacity 1..500, active flag.
* Book: unique id, shelf name, rating 0..100, pages 1..10000, title, active.
* At most 1024 active books and 64 shelves.
* History: a ring of up to 64 complete pre-mutation snapshots.

## Commands

### `SHELF name capacity`
Create a shelf. Errors: `ERR ARG` (name), `ERR NUM` (capacity), `ERR DUP`.
Success prints `OK SHELF <name>`.

### `ADD id shelf rating pages title...`
Create a book on an existing shelf. Validate id/name (`ERR ARG`), rating
(`ERR RATING`), pages (`ERR PAGES`), unique id (`ERR DUP`), shelf existence
(`ERR SHELF`), title (`ERR TITLE`), capacity (`ERR CAPACITY`), global limit
(`ERR LIMIT`). Success prints `OK ADD <id>` and records undo.

### `UPDATE id shelf rating pages`
Replace a book's shelf and numeric fields atomically. Validate the same numeric
and name rules, then `ERR ID`, `ERR SHELF`, and capacity of the target shelf.
Success prints `OK UPDATE <id>` and records undo.

### `REMOVE id`
Delete an existing book. `ERR ID` if absent. Success prints `OK REMOVE <id>`
and records undo.

### `SEARCH scope minRating maxPages`
`scope` is `*` or an existing shelf. Bounds are inclusive: rating
`0..100`, pages `0..10000`. Unknown shelf is `ERR SHELF`; numeric errors are
`ERR RATING` / `ERR PAGES`. Output starts with `RESULT <count>`, followed by:
`BOOK <id> <shelf> <rating> <pages> <title>` for each match. Ordering is rating
descending, then title ascending, then id ascending.

### `REPORT scope`
Aggregate the scope (`*` or a shelf). Output one line:
`REPORT <scope> <count> <totalPages> <avgRating> <medianRating> <highCount> <topId> <topTitle>`
Average is floor(totalRating/count); median of even counts is the floor average
of the two middle ratings. `highCount` counts ratings >= 80. `top` uses the
SEARCH order. Empty scope prints `REPORT <scope> 0 0 0 0 0 - -`.

### `UNDO`
Restore the latest pre-mutation snapshot. If history is empty print
`ERR HISTORY`; otherwise print `OK UNDO`. Undo itself is not recorded.

## Fixed Error Codes

`ARG`, `NUM`, `DUP`, `RATING`, `PAGES`, `TITLE`, `SHELF`, `ID`, `CAPACITY`,
`LIMIT`, `HISTORY`, `UNKNOWN`.

## Determinism

No clocks, randomness, external files, or floating point are used. All
arithmetic is exact non-negative integer arithmetic. Tie-breaking is explicit
and identical in Python, JavaScript, C++, and C.
