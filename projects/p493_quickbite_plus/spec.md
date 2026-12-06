# QuickBite Plus — line protocol spec

One command per line on stdin. Blank lines are ignored. `QUIT` or EOF exits 0.
Every response goes to stdout. Invalid input prints `ERR <CODE>` and never stops the loop.

## Tokens

Identifiers/names: 1..24 chars from `[A-Za-z0-9_-]`. Numbers are base-10 integers,
optionally negative, and range-checked per command. Money is integer cents,
ratings are basis points, so all arithmetic stays exact.

## Commands

| Command | Arity | Effect |
|---|---|---|
| `ADD_RESTAURANT rid name cuisine rating_bp capacity` | 5 | rating_bp 0..5000, capacity 1..999 |
| `ADD_DISH did rid name price_cents prep_ms score` | 6 | price 1..99999, prep 1..600, score 0..100 |
| `ADD_USER uid name cuisine budget_cents` | 4 | budget 0..1000000 |
| `ORDER oid uid did qty mode` | 5 | qty 1..99, mode PICKUP or DELIVERY |
| `CANCEL oid` | 2 | removes an open order |
| `MENU rid [max_price [limit]]` | 2..4 | defaults max_price 99999, limit 50 (1..50) |
| `RECOMMEND uid k` | 3 | k 1..20 |
| `KIT uid weeks budget_cents` | 4 | weeks 1..8 |
| `STATS` | 1 | aggregate report |
| `UNDO` | 1 | rolls back the last recorded mutation |

## Money rules

`subtotal = price_cents * qty`. Delivery fee is 250 cents when `subtotal < 2000`,
otherwise 0. Pickup is always free. `total = subtotal + fee`.

## Recommendation score (integers only)

```
affinity = 400 if dish cuisine equals user cuisine else 0
quality  = score * 10
wallet   = 300 if price <= budget else max(0, 300 - ((price - budget) * 3) // 100)
speed    = max(0, 200 - prep_ms // 5)
total    = affinity + quality + wallet + speed
```

Ranking: `total` desc, `score` desc, `price` asc, `did` asc.

## KIT planning

Candidates are all dishes ranked by `score` desc, `prep_ms` asc, `did` asc.
Each candidate costs `price_cents * weeks`. A candidate is taken when it still
fits the remaining budget and fewer than `weeks * 4` items are chosen; a
non-fitting candidate is skipped (`continue`) and planning goes on.

## Output shapes

```
OK RESTAURANT <rid>            OK DISH <did>            OK USER <uid>
OK ORDER <oid> <subtotal> <fee> <total>
OK CANCEL <oid> <refund>
OK UNDO <kind> <id>
DISH <did> <rid> <name> <price> <score> <prep>      ... END <count>
REC <did> <total> <price> <score>                   ... END <count>
ITEM <did> <qty> <line_total>        END <count> <spend> <score_sum>
STATS orders=<n> active=<n> revenue=<c> avg=<c> top_restaurant=<rid|-> top_dish=<did|-> actions=<n>
END 1
```

## Error codes

`ERR ARGS`, `ERR UNKNOWN`, `ERR BAD_ID`, `ERR BAD_NUM`, `ERR RANGE`, `ERR DUP`,
`ERR NO_RESTAURANT`, `ERR NO_DISH`, `ERR NO_USER`, `ERR NO_ORDER`,
`ERR CAPACITY`, `ERR EMPTY_HISTORY`, `ERR UNDO_BLOCKED`.

`ERR RANGE` covers a numeric token that parses but is outside its documented
window; `ERR BAD_NUM` covers a token that is not an integer at all.
