# EventPlanner — line protocol spec

All money values are integer cents, ratings are basis points `0..10000`.
One command per line; blank lines ignored; `QUIT` or EOF exits 0.

## Commands

- `EVENT <id> <type> <guests> <budget> <date> <reqs>` — type in `wedding|conference|party`,
  id `1..9999`, guests `1..100000`, budget `1..100000000`, date `20000101..20991231`,
  reqs either `-` or comma separated subset of `caterer,photographer,decorator,entertainment`.
- `VENDOR <id> <category> <name> <price> <capacity> <rating_bp> <tags>` — register a vendor.
- `UPDATE <vendor_id> <price> <capacity> <rating_bp>` — replace numeric vendor fields.
- `REMOVE <vendor_id>` — delete a vendor from the registry.
- `UNDO` — restore the most recent pre-mutation snapshot.
- `PLAN <event_id>` — budget greedy assignment, one vendor per required category.
- `RECOMMEND <event_id> <category> <k>` — top-k ranked eligible vendors.
- `QUERY <category> <min_rating_bp>` — filtered listing sorted by rating desc, price asc, id asc.
- `STATS <event_id>` — integer aggregates for the deterministic plan of that event.

## Vendor score (integer only)

```
fit_bp    = min(10000, capacity * 10000 / (guests * 2))
price_bp  = 10000 - min(10000, price * 10000 / budget)
score     = (rating_bp * 5 + fit_bp * 3 + price_bp * 2) / 10
```

Eligible for an event when `capacity >= guests` and `price <= budget`.
Ordering ties break by lower price, then lower vendor id.

## Output

`OK ...` on mutation, `ERR <CODE>` on rejected input, listings terminated by
`END <count>`, plan terminated by `TOTAL <spent> <left>`.
Codes: `SYNTAX`, `ARG`, `DUP_ID`, `NOT_FOUND`, `LIMIT`, `UNDO_EMPTY`, `UNKNOWN`.
