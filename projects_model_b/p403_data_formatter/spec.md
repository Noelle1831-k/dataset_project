# p403_data_formatter - Model B specification

A deterministic stdin/stdout table-formatting engine over signed integer cells.

## Protocol
Blank lines are ignored. Commands are whitespace-separated `KEY=VALUE` fields.
Unknown commands, malformed fields, extra/missing keys emit `ERR SYNTAX`.
Invalid typed arguments emit `ERR ARG`, unknown ids emit `ERR NOT_FOUND`,
impossible rollback counts emit `ERR RANGE`. All errors exit successfully.

## Commands
- `DEFINE id=<id> name=<name> cols=<c1,c2,...>` creates a table (1..8 unique columns).
- `APPEND id=<id> vals=<n1,n2,...>` appends one row matching the column count.
- `FILTER id=<id> col=<0-based> min=<int> max=<int>` keeps inclusive values.
- `FORMAT id=<id> action=<sort|dedupe|reverse> [col=<0-based>]` rewrites rows.
- `ROLLBACK id=<id> steps=<n>` restores a prior remembered table state.
- `REPORT id=<id>` prints row/duplicate counts and per-column integer statistics.
- `LEADERBOARD metric=<sum|rows|unique> top=<k>` ranks tables descending by value,
  then lexicographically by id.
- `EXIT` or `QUIT` ends the process.

Cell values and bounds are integers in [-1000000000, 1000000000].
Median uses floor division of the two middle values, including negatives.
Every mutation records a snapshot; history is capped at 128 snapshots.
