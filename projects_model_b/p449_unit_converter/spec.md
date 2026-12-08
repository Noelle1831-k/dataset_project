# Unit Converter CLI (Model B)

Integer-first line protocol. One command per line; blank lines ignored; `EXIT` or `QUIT`
terminates with status 0. All conversion arithmetic is scaled by `SCALE=1000000`.
Division truncates toward zero, including for negative numerators.

## Commands
- `DEFINE id=<name> category=<name> from=<name> to=<name> factor=<int> offset=<int>`
  Registers a linear rule `out = trunc(value*factor/SCALE) + offset`. Names are
  `[A-Za-z0-9_.:-]`, at most 24 chars. `factor` must be in `1..1000000000`; both
  integers are bounded by absolute value 1000000000.
- `UPDATE id=<name> [factor=<int>] [offset=<int>]` Updates at least one numeric field.
- `REMOVE id=<name>` Deletes a rule.
- `CONVERT id=<name> value=<int>` Applies a rule and increments its usage counter.
  The quantity is bounded by absolute value 5000000, preserving exact IEEE-754 parity.
- `FILTER category=<name> [from=<name>]` Emits aggregate statistics and matching
  records sorted by id, including cases where zero records match.
- `LEADERBOARD category=<name> [k=<int>]` Ranks active rules by descending usage,
  then ascending id. `k` defaults to 3 and is bounded `1..100`.
- `ROLLBACK steps=<int>` Restores snapshots preceding the last `steps` mutations.
  Rollback itself is not journaled. Invalid steps or excessive history changes nothing.

## Output
Success tokens: `OK`, `RESULT`, `STATS`, `TOP`, `RANK`. Failures are exactly one
`ERR <CODE>` line and never change state. Codes: `BAD_SYNTAX`, `BAD_INT`,
`BAD_NAME`, `DUPLICATE`, `NOT_FOUND`, `NO_HISTORY`, `UNKNOWN_COMMAND`.

## Journal
Every successful mutation snapshots registry state before applying it. At most 256
most-recent snapshots are retained. Rollback restores usage counters and records too.
