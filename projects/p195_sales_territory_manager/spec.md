# p195_sales_territory_manager

Headless line-protocol engine for sales territory management. All money and
quota values are integer **cents** (or integer quota units). No floating point.

## State

* Rep: `id` (string, unique), `name` (string, spaces allowed), `active` (bool).
* Territory: `id` (string, unique), `name`, `quota` (int >= 0), `region` (string).
* Assignment: territory -> rep, one rep per territory at most one assignment.
* Sales: each `RECORD` adds integer `amount` cents to a territory's `sales`.

## Commands

| Command | Form | Output |
|---|---|---|
| ADD_REP | `ADD_REP <id> <name...>` | `OK REP <id>` or `ERR ...` |
| ADD_TERR | `ADD_TERR <id> <quota> <region> <name...>` | `OK TERR <id>` |
| ASSIGN | `ASSIGN <terr> <rep>` | `OK ASSIGN <terr> <rep>` |
| RECORD | `RECORD <terr> <amount>` | `OK RECORD <terr> <total>` |
| UNASSIGN | `UNASSIGN <terr>` | `OK UNASSIGN <terr>` |
| QUERY | `QUERY <terr>` / `QUERY REP <id>` / `QUERY ALL` | listing lines |
| RANK | `RANK <n>` | top-n territories by attainment, ties by id asc |
| STATS | `STATS` / `STATS <region>` | aggregate integer stats |
| UNDO | `UNDO [k]` | `OK UNDO <count>` |
| QUIT | `QUIT` | nothing, exit 0 |

## Error codes

`ERR ARGS`, `ERR SYNTAX`, `ERR DUP`, `ERR NOENT`, `ERR DOMAIN`, `ERR CONFLICT`,
`ERR INACTIVE`, `ERR NOHIST`.

## Ranking key

Attainment is `sales * 10000 / quota` basis points when `quota > 0`, else
`10000` if `sales > 0` else `0`. Ties broken by territory id ascending
(lexicographic byte compare). Zero-quota territories rank after quota-bearing
ones with equal basis points.

## Determinism

Insertion-ordered listing, pure integer arithmetic, `QUERY ALL` sorted by id.
