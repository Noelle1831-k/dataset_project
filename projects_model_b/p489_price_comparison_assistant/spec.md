# Price Comparison Assistant (Model-B)

## Contract
A line-oriented, deterministic shopping offer engine. Reads commands from stdin and writes
canonical lines to stdout. Blank lines are ignored; `EXIT` or `QUIT` ends the process with
status 0. Invalid commands never terminate the process and emit an `ERR <CODE>` line.

All money is integer cents, reliability is integer basis points (0..10000), and every
derived value uses truncating non-negative integer division. No floating point is used.

## Entities
An offer has `offer_id`, `product_id`, `retailer`, `price`, `shipping`, `stock`, `rating`
and a revision counter. `landed = price + shipping`, and
`score = rating * 1000000 / landed` (floor). Identifiers are case-sensitive and use only
ASCII letters, digits, `_` and `-`; offer/product ids are at most 24 characters and
retailers at most 16. Limits: price 1..100000000, shipping 0..1000000,
stock 0..1000000, rating 0..10000.

## Commands
- `REGISTER <offer> <product> <retailer> <price> <shipping> <stock> <rating>`
  Creates an offer, revision 1. Duplicate ids are `ERR DUP`.
- `UPDATE <offer> <key>=<value> [...]`
  Keys: `price`, `shipping`, `stock`, `rating`; at least one is required, duplicates are
  invalid. Revision increments once. Missing offer is `ERR NOT_FOUND`.
- `REMOVE <offer>` deletes an existing offer.
- `FILTER <product> [retailer=R] [max_landed=N] [min_rating=N] [in_stock=0|1]
  [sort=landed|score|rating|stock] [desc=0|1]`
  Prints a header and matching `OFFER` rows. No matches is `ERR EMPTY`.
- `COMPARE <product> [limit=N]` ranks offers by score descending, then landed ascending,
  rating descending, stock descending and offer id ascending. Prints a summary and
  `RANK` rows; savings compare the best landed cost with the worst listed offer.
- `ROLLBACK <steps>` restores the registry from the snapshot recorded before the given
  number of successful mutations and truncates that journal tail.
- `REPORT [product=<id>]` prints count, mean, lower median, nearest-rank p90, extrema,
  average rating and a `> 2*median` outlier count. Empty scope is `ERR EMPTY`.

Successful mutation lines begin `OK`; queries begin `FILTER`, `COMPARE` or `REPORT`.
Filters are all ANDed. Every command has a fixed tie-break chain so output is
independent of insertion order beyond offer-id ordering.
