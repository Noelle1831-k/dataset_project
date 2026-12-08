# Festival Planner (Model-B specification)

A deterministic stdin/stdout simulation. Blank lines are ignored. Every malformed,
unknown, or out-of-state command prints exactly one `ERR <CODE>` line and leaves the
engine usable. `EXIT` and `QUIT` terminate with status 0.

## Commands

- `INIT budget=<0..1e9> capacity=<1..1e6> weather=<0..100> competition=<0..100>`
  Resets the festival and journal; prints `OK INIT ...`.
- `BOOK id=<token> name=<token> genre=<rock|pop|jazz|electronic|folk|hiphop> fee=<0..1e9> draw=<0..1e7>`
  Adds an active artist. IDs are unique.
- `UPDATE id=<id> [fee=<int>] [draw=<int>] [status=<active|inactive>]`
  Applies at least one supplied field.
- `REMOVE id=<id>` deletes a lineup entry.
- `RUN tickets=<0..1e6> price=<0..1000> promo=<0..1e6>`
  Advances one day. Demand is weather/competition adjusted and promotion boosted.
  Attendance is bounded by capacity, offered tickets, and demand. Ticket revenue,
  artist fees, promotion, and logistics are settled into the budget.
- `ROLLBACK steps=<1..n>` restores the snapshot taken before the nth prior mutation.
- `REPORT [mode=summary|lineup|leaderboard|journal] [genre=<g>] [sort=name|fee|draw|score] [limit=<n>]`
  Summary and statistics, filtered/sorted lineup, active-artist leaderboard, or audit log.

## Integer rules

All money, attendance, satisfaction, means, medians and percentiles are base-10
integers. Floor division is used only for non-negative operands. Sorting always has
an ID tie-break. A successful RUN reports one of `alert=none|soldout|risk|competition|bankrupt`.

## Errors

`SYNTAX`, `ARG`, `COMMAND`, `STATE`, `NOT_FOUND`, `DUPLICATE`, `EMPTY`, `ROLLBACK`,
`LIMIT`.
