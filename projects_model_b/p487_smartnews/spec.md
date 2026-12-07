# SmartNews Model-B Protocol

All commands are line oriented on standard input. Tokens are separated by
ASCII whitespace and every argument has the canonical form `key=value`.
Commands are case-insensitive; output uses canonical upper-case words.
Blank lines are ignored. `EOF`, `EXIT`, and `QUIT` terminate with status 0.

## Commands

- `REGISTER id=<id> topic=<topic> source=<source> score=<0..100>
  quality=<0..100> freshness=<0..100> [status=live|muted]`
- `UPDATE id=<id> [topic=] [source=] [score=] [quality=] [freshness=] [status=]`
- `REMOVE id=<id>`
- `PREF user=<user> topic=<topic> weight=<0..100>`
- `RECOMMEND user=<user> [limit=<1..20>]`
- `FILTER [topic=] [source=] [status=] [min_score=<0..100>]`
- `INSPECT id=<id>`
- `REPORT`
- `ROLLBACK [n=<1..64>]`

## Ranking and arithmetic

Recommendation candidates are live articles whose topic occurs in the user's
preference profile. Relevance is exactly:

`2 * score + quality + freshness + floor(weight * score / 100)`

All arithmetic is non-negative integer arithmetic. Ranking ties resolve by
relevance descending, quality descending, then article id ascending. Filter
results sort by score descending, quality descending, then id ascending.
Metrics mean and median are returned in basis points (`0..10000`), calculated
with integer floor division.

Every mutation that succeeds records a full state snapshot before it is
applied. `ROLLBACK n` replays the latest snapshots; if fewer are available it
restores all of them. The journal retains at most 64 snapshots.

## Output and errors

Successful operations emit one or more canonical records (`OK`, `RECOMMEND`,
`FILTER`, `ARTICLE`, or `REPORT`). Invalid input emits one line beginning with
`ERR` and the process continues. Error codes are `SYNTAX`, `ARG`, `RANGE`,
`DUPLICATE`, `NOT_FOUND`, or `EMPTY`. The process never exits non-zero for a
protocol error.
