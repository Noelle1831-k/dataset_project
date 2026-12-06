# Solar System Explorer — Line Protocol Spec

Every request is one line read from stdin. Tokens are separated by runs of
whitespace. Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Unknown commands and malformed input print a single `ERR <CODE>` line and
process the next line; the process never exits non-zero.

## Registry record

`<id> <name> <kind> <parent> <orbit_days> <radius_km> <distance_km> <discovered>`

- `id`: 1..24 chars from `[A-Za-z0-9_-]`. Unique, compared bytewise.
- `name`: 1..32 chars, no whitespace (it is a token).
- `kind`: one of `PLANET`, `MOON`, `DWARF`, `COMET`, `ASTEROID`.
- `parent`: `-` for a root body, otherwise an existing id. The graph must stay acyclic.
- `orbit_days >= 1`, `radius_km >= 1`, `distance_km >= 0`, `discovered` signed.
- Integers are parsed strictly (optional single `+`/`-`, then digits) and must
  lie in `[-1000000000000, 1000000000000]`.

## Commands

| Command | Form | Success output |
| --- | --- | --- |
| ADD | `ADD id name kind parent orbit radius distance discovered` | `OK ADD id` |
| UPDATE | `UPDATE id field value` | `OK UPDATE id field canonical_value` |
| DEL | `DEL id` | `OK DEL id` |
| UNDO | `UNDO` | `OK UNDO ADD\|UPDATE\|DEL` |
| LIST | `LIST` \| `LIST KIND kind` \| `LIST PARENT id` | rows then `COUNT n` |
| TOPK | `TOPK metric k` | `<rank> <id> <value>` rows then `END n` |
| SIM | `SIM id days` | `OK SIM id orbits=<o> rem=<r> phase=<p>` |
| PATH | `PATH id` | `OK PATH id depth=<d> chain=<a>b>...` |
| WINDOW | `WINDOW metric lo hi` | `<id> <value>` rows then `AGG ...` |
| STATS | `STATS` | `KIND` rows then `TOTAL ...` |

`field` is one of `name kind parent orbit_days radius_km distance_km discovered`.
`metric` is one of `radius distance orbit year` (`year` maps to `discovered`).

LIST row: `<id> <name> <kind> <parent> <orbit> <radius> <distance> <discovered>`,
ordered by id ascending. `COUNT` follows the rows.

TOPK: `k` in `1..100`, metric value descending then id ascending. Emits at most
`k` rows (fewer if the registry is smaller) and `END <emitted>`.

SIM: `days >= 0`. `orbits = days // orbit_days`, `rem = days % orbit_days`,
`phase = (rem * 360) // orbit_days` (integer floor, non-negative operands only).

PATH: walks parent links from the body to the root, `chain` is
`body>parent>...>-`, `depth` is the number of edges.

WINDOW: `lo <= hi`; rows are metric ascending then id ascending, followed by
`AGG count=<c> sum=<s> min=<mn> max=<mx> mean=<mean> median=<med>`.
`mean = sum // count`. `median` is the middle value, or the floor of the mean of
the two middle values. Empty selections report zeroes.

STATS: one `KIND <kind> <count>` line per non-empty kind, sorted by kind, then
`TOTAL bodies=<n> radius=<sum> distance_mean=<m> distance_median=<md> deepest=<id>`.
`deepest` is the largest parent-chain depth, ties broken by id ascending, `-`
when the registry is empty.

UNDO is single-level LIFO over the last 200 successful mutations (ADD, UPDATE,
DEL). Undoing ADD removes the body, undoing UPDATE restores the previous field
value, undoing DEL re-inserts the full record.

## Validation order and error codes

ADD: token count, id, name, kind, parent token, four integers, ranges, duplicate
id, parent existence, cycle.
UPDATE: token count, id, field, existence, value.
DEL: token count, id, existence, children.

`ERR SYNTAX`, `ERR BAD_ID`, `ERR BAD_NAME`, `ERR BAD_KIND`, `ERR BAD_PARENT`,
`ERR BAD_VALUE`, `ERR BAD_FIELD`, `ERR BAD_METRIC`, `ERR BAD_RANGE`, `ERR LIMIT`,
`ERR DUP_ID`, `ERR NOT_FOUND`, `ERR HAS_CHILDREN`, `ERR CYCLE`, `ERR EMPTY_HISTORY`,
`ERR UNKNOWN_CMD`.
