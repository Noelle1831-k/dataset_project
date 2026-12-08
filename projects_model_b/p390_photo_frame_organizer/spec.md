# Photo Frame Organizer — Model B CLI Specification

## Protocol
The engine reads whitespace-separated commands from standard input. Blank lines are ignored.
Commands are case-insensitive; field keys and token values are normalized to lowercase.
Every command ends with exactly one status line. Invalid input yields `ERR <CODE>` and never
a nonzero exit. `EXIT` or `QUIT` (or end of input) leaves the engine with exit code 0.

## Frame fields
`id` (1..16 chars, `[a-z0-9][a-z0-9_-]*`), `name`, `theme` (1..16 chars), `width` and
`height` (1..2000), `rating` (0..100), `status` (`active` or `retired`), and `tags`
(comma-separated, at most 8 unique tags of 1..12 chars each). Width and height are integers.
`area=width*height`. All arithmetic uses exact integers.

## Commands
* `REGISTER id=<id> name=<token> theme=<token> width=<n> height=<n> rating=<n> [status=<s>] [tags=<csv>]`
  Adds a new frame. Duplicate ids fail with `ERR CONFLICT`.
* `UPDATE id=<id> [name=] [theme=] [width=] [height=] [rating=] [status=] [tags=]`
  Changes at least one mutable field. A missing id yields `ERR NOT_FOUND`.
* `REMOVE id=<id>` removes a frame; missing id yields `ERR NOT_FOUND`.
* `FILTER [theme=] [status=] [tag=] [min_width=] [max_width=] [min_height=] [max_height=] [min_rating=] [max_rating=] [min_area=] [max_area=] [sort=id|rating|width|height|area] [order=asc|desc] [limit=]`
  Prints filtered frames, a statistical summary, and a final count. Defaults: sort=id,
  order=asc, limit=50. Ties are always resolved by ascending id.
* `LEADERBOARD [metric=rating|area|width|height] [top=<1..50>]`
  Prints descending metric ranks; ties resolve by ascending id. Defaults metric=rating,
  top=3.
* `ROLLBACK version=<n>` restores a recorded snapshot (`0 <= n <= current version`).
  Restoring an older snapshot appends a new version; restoring the current version is a no-op.
* `INSPECT id=<id>` prints one canonical frame record. Missing id yields `ERR NOT_FOUND`.

Successful mutations are versioned. Version 0 is the empty catalog. Output is canonical and
field order is fixed, so all four implementations are byte-for-byte compatible.

## Canonical records
`FRAME id=<id> name=<name> theme=<theme> width=<n> height=<n> rating=<n> status=<s> tags=<csv>`
Tags are sorted and joined by commas; an empty tag list is printed as `tags=`.

`FILTER` emits `RESULT count=<n>`, records, `STATS count=<n> mean_rating=<n>
median_rating=<n> min_area=<n> max_area=<n> mean_area=<n>`, and `END count=<n>`.
Empty results use zeros in `STATS`. Means and medians are lower-order integer statistics.

`LEADERBOARD` emits `RANK position=<n> id=<id> value=<n>` lines and `END count=<n>`.

## Error codes
`ERR SYNTAX` malformed command or token; `ERR ARG` invalid field, type, range, or combination;
`ERR NOT_FOUND` absent id or rollback version; `ERR CONFLICT` duplicate id. Errors do not
mutate state and do not advance versions.
