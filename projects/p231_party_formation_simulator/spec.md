# Party Formation Simulator — CLI Contract

Deterministic stdin -> stdout engine. One command per line, tokens split on
whitespace, blank lines ignored. `QUIT` prints `BYE` and exits 0; `EOF` exits 0.
Every invalid request prints exactly one `ERR <CODE>` line and never aborts.

## State

A roster of at most **12** heroes, each `id role atk defn util name`, stats are
integers in `0..999`. Roles: `TANK HEALER DPS CASTER SUPPORT` (that order).
A *current formation* (up to 5 ids) plus its score is remembered until any
mutation or `INIT` invalidates it. An undo history keeps up to 64 snapshots.

## Commands

| Command | Success output |
|---|---|
| `INIT` | `OK INIT` |
| `ADD id role atk defn util name` | `OK ADD id` |
| `UPD id field value` (field: atk/defn/util/role/name) | `OK UPD id field` |
| `DEL id` | `OK DEL id` |
| `FORM k` (1 <= k <= 5) | `FORMATION score id1 .. idk` |
| `EVAL` | 5 lines: `EVAL score`, `STAT sum`, `COVER bonus distinct`, `SYN synergy`, `PENALTY penalty` |
| `UNDO [n]` | `OK UNDO restored count` |
| `QUERY ALL` | `LIST count` then `id role atk defn util name` per hero (id order) |
| `QUERY ROLE role` | same listing filtered by role |
| `QUERY RANGE lo hi` (inclusive total = atk+defn+util) | same listing |
| `QUERY TOP k metric` (metric: atk/defn/util/total) | `TOP metric k` then `id value` (value desc, id asc) |
| `QUERY ID id` | `HERO id role atk defn util name` |
| `STATS` | `STATS n`, 5 `ROLE role n` lines, `TOTAL a d u`, `AVG a d u` (floor), `MEDIAN a d u` (floor), `BEST id total` (`- 0` when empty) |
| `QUIT` | `BYE` |

## Formation score (pure integers)

`score = stat_sum + 25 * distinct_roles + pair_synergy - 10 * duplicate_pairs`

`pair_synergy` is the sum of the symmetric role matrix over every unordered
hero pair, `duplicate_pairs = sum C(role_count, 2)`. `FORM k` enumerates every
k-subset of the roster (n <= 12) and keeps the highest score; equal scores are
broken by the lexicographically smallest ascending id sequence.

## Error codes

`ERR ARGS` (arity/format), `ERR CMD` (unknown command), `ERR ID`, `ERR ROLE`,
`ERR STAT` (non-integer or outside 0..999), `ERR NAME`, `ERR FIELD`,
`ERR DUP`, `ERR FULL`, `ERR NOENT`, `ERR K`, `ERR RANGE`, `ERR NO_SOLUTION`,
`ERR NO_FORMATION`.
