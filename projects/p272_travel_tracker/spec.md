# Travel Tracker (p272)

Pure stdin -> stdout line protocol. Blank lines are ignored; `QUIT` or EOF exits 0.
Every error prints one `ERR <CODE>` line on stdout and keeps the process alive.

## State

A trip is `id` (1..16 chars of A-Z a-z 0-9 _ -), `dest` (1..24 same alphabet),
`year` (1900..2100), `days` (1..365), `rating` (0..100), `cost` (0..10000000 cents).
`id` is unique. Mutations are ADD, UPDATE and DEL.

Score of a trip: `rating * 10 + days * 2 + cost / 1000` (integer division).

## Commands

- `ADD id dest year days rating cost` -> `OK ADD <id>`; duplicate -> `ERR DUP`;
  bad arity/type -> `ERR SYNTAX`; out-of-domain -> `ERR DOMAIN`.
- `UPDATE id field value` (field: dest|year|days|rating|cost) -> `OK UPDATE <id>`;
  unknown id -> `ERR NOTFOUND`; unknown field -> `ERR ARG`; bad value -> `ERR DOMAIN`.
- `DEL id` -> `OK DEL <id>`; unknown -> `ERR NOTFOUND`.
- `UNDO` -> `OK UNDO <id>` restoring the previous mutation (ADD is inverted by
  removal, DEL by re-insertion, UPDATE by snapshot restore); empty stack -> `ERR EMPTY`.
- `LIST` | `LIST YEAR <y>` | `LIST RATING <r>` -> header `LIST <n>` then one
  `TRIP id dest year days rating cost` per trip, ordered year asc, then id asc.
  `RATING <r>` keeps trips with rating >= r (0..100).
- `RANK <k>` (1..1000) -> `RANK <n>` then `R <pos> <id> <score>` for the first
  min(k, n) trips by score desc, then id asc.
- `STATS` -> single line
  `STATS trips=<n> days=<d> cost=<c> avg=<a> median=<m> years=<y> best=<id-or-->`.
  `avg` is floor of total rating / n; `median` is the lower median of sorted
  ratings `ratings[(n-1)//2]`; `years` counts distinct years; `best` is the
  highest score (ties by smallest id), `-` when empty.
- `PLAN <budget>` -> planned trips are those with year >= 2026. Greedily take the
  cheapest first (ties by id asc) while the running cost stays <= budget; print
  `PLAN count=<n> cost=<c> ids=<comma-list|->`.
- `QUIT` -> exit 0; any other verb -> `ERR SYNTAX`.

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR DUP`, `ERR NOTFOUND`, `ERR EMPTY`, `ERR DOMAIN`, `ERR RANGE`.

All arithmetic is exact non-negative integer arithmetic; no floating point is emitted.
