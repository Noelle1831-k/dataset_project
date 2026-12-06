# BookTrack CLI Specification

BookTrack is a deterministic stdin-to-stdout reading tracker. Blank lines are ignored.
Every command is a whitespace-separated token line. Successful commands print exactly
the records described below. Invalid commands print `ERR <CODE>` and do not change
state. EOF or `QUIT` exits with status 0.

## State

A book has `id`, `title`, `genre`, `total` pages, `priority` (0..100), and
`pages_read` (0..total). Derived status is `unread` (0 read), `reading` (partial),
or `read` (all pages). Book ids are unique. The state also holds one optional
global reading goal in pages (0 means unset).

## Commands

- `ADD id title total genre priority` creates an unread book. `total` is 1..1000000,
  `priority` is 0..100. Duplicate ids are rejected with `ERR DUP`.
- `LOG id pages` adds positive progress, capping at `total`; at the cap status
  becomes `read`. Logging against a finished book is `ERR STATE`.
- `EDIT id FIELD value` updates `TITLE`, `GENRE`, `TOTAL`, or `PRIORITY`. Lowering
  total below progress clamps progress to the new total. Unknown fields are
  `ERR ARG`.
- `DEL id` removes a book.
- `LIST` lists all books by ascending id. Forms:
  `LIST STATUS <all|unread|reading|read>`, `LIST GENRE <genre>`,
  `LIST TOP <k>` ranks by floor(progress*10000/total) descending, priority
  descending, then id ascending.
- `STATS` prints aggregate statistics, integer average/median total pages, goal
  progress in basis points, and one genre recommendation.
  `STATS GOAL <pages>` first sets the goal (0..10000000), then prints statistics.
- `UNDO` restores the state before the most recent successful mutation.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR NOT_FOUND`, `ERR STATE`,
`ERR EMPTY`. All invalid input is graceful and the process continues.

## Output

`ADD` / `LOG` / `EDIT` / `DEL` print `OK ...` records. `LIST` prints `BOOK ...`
or `RANK ...` lines. `STATS` prints `STATS ...`, `METRIC ...`, and `RECOMMEND ...`
lines. `UNDO` prints `OK UNDO <remaining-depth>`.
