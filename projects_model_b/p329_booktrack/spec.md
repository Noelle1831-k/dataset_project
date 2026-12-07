# BookTrack Model-B Specification

BookTrack is a deterministic stdin/stdout line-protocol reading tracker. Every line begins with a
command; remaining tokens are `key=value` pairs separated by single spaces. Blank lines are ignored.
All numeric values are integers. Invalid input prints one `ERR <CODE>` line and never terminates the
process. `EXIT`, `QUIT`, or EOF ends the program with status 0.

## Commands

- `PROFILE user=<id> name=<token> goal=<pages>` creates or updates a profile and reading goal.
- `ADD user=<id> book=<id> title=<token> pages=<n> [state=want|reading|read]` creates a book entry.
  A new `read` entry has all pages read; `want` starts at page 0.
- `READ user=<id> book=<id> delta=<n>` advances pages. Overshooting the book is `ERR RANGE`; hitting
  the final page triggers status `read`; starting from `want` triggers `reading`.
- `STATUS user=<id> book=<id> state=<want|reading|read>` applies a deterministic transition. `read`
  fills the book. Demoting a partially read book to `want` is `ERR STATE`.
- `REMOVE user=<id> book=<id>` removes a reading-list entry.
- `REPORT user=<id>` prints aggregate statistics. `REPORT scope=filter user=<id> [state=...]
  [min=<pages>] [sort=book|title|progress] [order=asc|desc]` lists matches. `REPORT scope=leaderboard
  [top=<k>]` ranks profiles by score.
- `ROLLBACK steps=<n>` restores the last `n` successful mutations, one journal snapshot at a time.

## Fixed metrics

`pct = pages*100/total` (integer floor), `mean = pages/books`, and median uses floor averaging for an
even count. `goal_pct = pages*100/goal`. Leaderboard `score = pages*100 + read*20 + goal_pct`, ranked
by score descending, then book count descending, then user id ascending. Filtering is deterministic:
selected sort key first, then book id ascending for ties. Reports use canonical tokens and no floats.
