# Financial Advisor (Model B)

Deterministic stdin -> stdout advisory desk. Each input line is one command; blank
lines are ignored. `EXIT`, `QUIT`, or EOF terminates with status 0. All money is a
non-negative integer number of cents; all percentages are integer basis points and
use floor division.

## Commands

- `REGISTER client=<id> name=<token> budget=<int> risk=<low|mid|high>`
  Adds a client. ID is 1..16 alphanumeric/underscore characters; name is 1..20
  alphanumeric/underscore/hyphen characters. Budget is 0..1,000,000,000,000.
  Duplicate IDs yield `ERR DUP`.
- `ADVISE client=<id> product=<cash|bond|fund|equity> amount=<int>`
  Allocates free budget to one product. Amount must be 1..1,000,000,000,000 and
  must not exceed free budget (`ERR BUDGET`). Risk policy: low-risk clients may
  hold cash/bond, mid-risk clients may also hold fund, high-risk clients may hold
  every product (`ERR POLICY`). When invested reaches at least 80% of budget the
  reply adds `ALERT CONCENTRATION pct=<invested*100/budget>`.
- `REPORT client=<id>` prints a canonical block ending in `END`.
- `FILTER [risk=<tier>] [min_budget=<int>] [max_budget=<int>] [product=<code>] [sort=id|budget|score] [limit=<int>]`
  Inclusive budget bounds, product means "has a non-zero allocation". Bounds
  `min_budget > max_budget` yield `ERR ARG`. Default sort is `id` ascending;
  `budget` and `score` sort descending with ID ascending as the tie-break.
- `LEADERBOARD [k=<int>]` ranks clients by score descending then ID ascending.
  It prints rank rows (or `EMPTY`), one `STATS` line over all clients, and `COUNT`.
- `ROLLBACK [steps=<int>]` restores whole-registry snapshots recorded before each
  mutation. It reverts at most the available journal length and is not itself
  journaled.

## Products and scoring

| product | risk requirement | expected return |
|---------|------------------|-----------------|
| bond    | low              | 300 bps         |
| cash    | low              | 100 bps         |
| equity  | high             | 700 bps         |
| fund    | mid              | 450 bps         |

Gain for an allocation is `amount * bps // 10000`. Score is
`budget + sum(gain)`. Report yield is `gain * 10000 // budget` (0 when budget
is 0). Stats use the lower median, integer mean, and maximum of all client
scores.

## Error protocol

Malformed tokens/keys/identifiers -> `ERR SYNTAX`; bad numbers, enums, ranges ->
`ERR ARG`; unknown product -> `ERR PRODUCT`; unknown client -> `ERR NOT_FOUND`;
policy violation -> `ERR POLICY`; insufficient free budget -> `ERR BUDGET`;
empty journal -> `ERR EMPTY`. Every error keeps the process alive and exits 0
at end of input.
