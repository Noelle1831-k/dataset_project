# BookWorm Search — Line Protocol Specification (Model B)

Engine reads `stdin`, writes `stdout`. Blank lines are ignored. `EOF`, `EXIT` and
`QUIT` terminate with status `0`. Every malformed request answers `ERR <CODE>` on a
single line and leaves the library untouched.

## Record shape

`id|title|author|year|genre|keywords|rating|pages|status`

* `id` — 1..64 chars from `[A-Za-z0-9_-]`, unique.
* `title`, `author` — 1..120 printable chars, no `|`.
* `year` — integer `1000..2100`.
* `genre` — 1..40 chars, lowercased for comparison.
* `keywords` — `;` separated, or `-` for none.
* `rating` — integer per-mille `0..1000` (exact arithmetic only).
* `pages` — integer `1..100000`.
* `status` — `available|borrowed|wishlist|lost` (default `available`).

## Commands

| Command | Form | Output |
|---|---|---|
| `REGISTER` | `REGISTER id\|title\|author\|year\|genre\|keywords\|rating\|pages` | `OK <id>` |
| `UPDATE` | `UPDATE <id> field=value [field=value...]` | `OK <id>` |
| `REMOVE` | `REMOVE <id>` | `OK <id>` |
| `SEARCH` | `SEARCH [q=..][genre=..][year_min=..][year_max=..][rating_min=..][rating_max=..][pages_max=..][status=..][sort=..][limit=..]` | `OK <n>` + rows |
| `LEADERBOARD` | `LEADERBOARD k=<n> [genre=..]` | `OK <n>` + `rank\|id\|rating\|title` |
| `REPORT` | `REPORT [genre=..] [status=..]` | metric lines |
| `ROLLBACK` | `ROLLBACK n=<k>` | `OK <applied>` + `UNDO <seq>\|<op>\|<id>` |

`UPDATE` values are single whitespace tokens, so a replacement title may not
contain spaces; `REGISTER` titles may. This keeps the grammar portable.

## Sorting and tie-breaks

Default `SEARCH` order is `rating` descending, then case-insensitive `title`
ascending, then `id` ascending. `sort` accepts `rating_desc`, `rating_asc`,
`year_desc`, `year_asc`, `title_asc`, `pages_asc`. Every order is a total order,
so results are byte-identical across languages.

## Report metrics (integer only)

`COUNT`, `RATING_MEAN` (`sum // n`), `RATING_MEDIAN` (middle, or floor-averaged
pair for even `n`), `RATING_P90` (nearest-rank `(90*n+99)//100 - 1`),
`OUTLIERS` (rating strictly outside `[mean-200, mean+200]`), `PAGES_TOTAL`,
`TOP_GENRE` (`genre|count`, lexicographic tie-break). Empty selection: `ERR EMPTY`.

## Error codes

`SYNTAX`, `UNKNOWN_CMD`, `BAD_ARG`, `NOT_FOUND`, `DUPLICATE`, `EMPTY`, `RANGE`.

## Rollback semantics

Each successful `REGISTER`, `UPDATE` or `REMOVE` appends one journal entry holding
the inverse snapshot. `ROLLBACK n=k` replays up to `k` entries newest-first and
reports each undone sequence number. A dry journal answers `ERR EMPTY`.
