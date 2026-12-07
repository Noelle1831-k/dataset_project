# Travel Experiences — CLI protocol (Model-B)

One command per line on stdin, one or more lines on stdout. Blank lines are ignored.
EOF, `EXIT` and `QUIT` end the session with exit code 0. Unknown/invalid input never
crashes: it prints `ERR <CODE>` and continues. All arithmetic is exact integer math.

## Entity
`id` (1..32 chars `[a-z0-9_-]`), `name` (1..40 chars `[A-Za-z0-9_-]`),
`theme` in {adventure, culture, cuisine, nature, wellness}, `duration` minutes 1..100000,
`cost` cents 0..10000000, `region` (1..24 chars), `slots` 0..10000,
`status` in {active, paused}. Derived: `rating_bp = rating_sum*10000/rating_count`
(floor, 0 when unreviewed), `revenue` cents, `bookings`.

## Commands
- `REGISTER id=<id> name=<name> theme=<t> duration=<m> cost=<c> region=<r> slots=<n>`
  -> `OK REGISTER id=<id>` (all fields required, id unique).
- `UPDATE id=<id> [cost=<c>] [slots=<n>] [status=<s>] [duration=<m>]`
  -> `OK UPDATE id=<id>`; at least one field, no unknown fields.
- `REMOVE id=<id>` -> `OK REMOVE id=<id>` (entity leaves the catalog; journaled).
- `BOOK id=<id> guests=<g>` (1..20) -> `OK BOOK id=<id> guests=<g> total=<cents> left=<slots>`
  Budget check: paused -> `ERR PAUSED`, insufficient slots -> `ERR NO_SLOTS`.
- `REVIEW id=<id> rating=<1..5>` -> `OK REVIEW id=<id> rating_bp=<bp> reviews=<n>`.
- `FILTER [theme=<t>] [min_cost=<c>] [max_cost=<c>] [min_duration=<m>] [max_duration=<m>]
  [sort=<cost|rating|duration|revenue|id>] [order=<asc|desc>] [limit=<1..100>]`
  -> `RESULT count=<n>` then `ROW id=... theme=... duration=... cost=... rating_bp=... slots=... revenue=...`
  Ties always break by ascending id. Default sort=id, order=asc, limit=20 (limit=0 -> `ERR RANGE`).
- `LEADERBOARD k=<1..50> [theme=<t>]` -> `RANK <pos> <id> rating_bp=<bp> reviews=<n>`;
  order: rating_bp desc, reviews desc, id asc. Empty catalog -> `ERR EMPTY`.
- `REPORT` -> single line `REPORT count=<n> active=<n> paused=<n> slots=<n> cost=<n>
  revenue=<n> mean_cost=<n> median_cost=<n> p90_cost=<n> mean_rating_bp=<n> outliers=<n>`;
  mean/median/p90 are floor integer cents; `outliers` counts entities with cost > 2*mean_cost.
  Empty catalog -> `ERR EMPTY`.
- `ROLLBACK [n=<1..100>]` -> `OK ROLLBACK undone=<k> remaining=<j>`; reverts the last k
  journaled mutations in reverse order. If k exceeds history -> `ERR NO_HISTORY` with no change.
  ROLLBACK itself is never journaled.

## Error codes
`ERR SYNTAX`, `ERR TYPE`, `ERR RANGE`, `ERR UNKNOWN_CMD`, `ERR DUP_KEY`, `ERR EXTRA_ARG`,
`ERR BAD_ID`, `ERR BAD_THEME`, `ERR BAD_STATUS`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR NO_FIELDS`, `ERR BAD_FIELD`, `ERR PAUSED`, `ERR NO_SLOTS`, `ERR EMPTY`,
`ERR NO_HISTORY`. Every error keeps exit code 0.

## Fixed formatting
Plain base-10 integers, no floats, no padding, single space between tokens, `\n` line ends.
