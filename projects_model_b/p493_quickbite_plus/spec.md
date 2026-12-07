# QuickBite Plus — Model B CLI contract

## Protocol
UTF-8 lines from stdin to stdout. Blank lines are ignored. Each non-blank line is
`COMMAND key=value ...`. Known commands end with `EXIT` or `QUIT`; unknown syntax
yields `ERR SYNTAX`, unknown commands `ERR UNKNOWN_CMD`. All errors exit 0.

## Domain
A dish has `id`, `restaurant`, `price` (integer cents), `rating` (basis points),
`prep` (minutes), `cuisine`, `diet`, and `active` (0/1). The value score is
`rating * 100000 / (price + 250 * prep + 1)` using non-negative integer division.

## Commands
- `REGISTER id=... restaurant=... price=... rating=... prep=... cuisine=... diet=...`
  adds a dish. Bounds: price 0..200000, rating 0..10000, prep 1..180.
- `UPDATE id=... [price=...] [rating=...] [prep=...] [active=0|1]` edits a dish.
- `REMOVE id=...` deletes a dish.
- `FILTER [max_price=...] [min_rating=...] [cuisine=...] [diet=...] [active=0|1]
  [sort=value|rating|price|prep|id] [order=asc|desc] [limit=1..50]` scans the
  catalog. Default sort is value descending, limit 10. Ties use ascending id.
- `PLAN user=... budget=... count=... [cuisine=...] [diet=...] [mode=pickup|delivery]`
  greedily fills a meal kit by value score. Delivery adds 499 cents. If the
  budget cannot cover the fee, `ERR BUDGET`; no eligible dish gives `ERR NO_MATCH`.
- `ROLLBACK [steps=...]` restores journal snapshots, at most available entries.
- `REPORT` prints catalog statistics, premium counts, and top choices.
- `INSPECT` is deliberately absent; `FILTER` is the discovery surface.

## Determinism
No clocks, randomness, network, or external files. Percentile uses nearest rank,
median uses the lower middle for even sizes, and means use floor division.
