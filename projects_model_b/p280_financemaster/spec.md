# FinanceMaster (Model-B cohort)

Deterministic, turn-based corporate finance simulation. All money is expressed in
integer cents and all rates in integer basis points (`10000` = 100.00 %). No floats,
no clock, no randomness: identical input lines produce identical output on every
runtime.

## Protocol

One command per line on stdin. Blank lines are ignored. `EXIT` / `QUIT` / EOF
terminates with status `0`. Invalid input never terminates the engine: it emits an
`ERR <CODE>` line and keeps processing.

## State

| field       | meaning                                        |
|-------------|------------------------------------------------|
| `cash`      | treasury in cents (may go negative once)        |
| `revenue`   | baseline revenue per turn at price index 10000  |
| `opex`      | baseline operating expense per turn             |
| `price_bp`  | price index, `5000..15000`, starts at `10000`   |
| `staff`     | head-count units                                |
| `market_bp` | market momentum index, clamped `0..20000`       |
| `turn`      | current turn, starts at `1`                     |
| `bankrupt`  | set when cash drops below zero                  |

Derived per-turn figures:

```
elastic   = 10000 - idiv(price_bp - 10000, 4)
revenue'  = idiv(revenue * elastic, 10000)
revenue'  = idiv(revenue' * market_bp, 10000)
profit    = revenue' - opex
score     = idiv(cash,1000) + idiv(profit,100) + idiv(market_bp - 10000, 20)
```

`idiv` is integer division truncated toward zero, which every runtime implements
identically.

## Commands

* `INIT cash=<c> revenue=<r> opex=<o>` — initialise the company once.
  `OK cash=<c> revenue=<r> opex=<o> turn=1`
* `ACT kind=<KIND> amount=<n>` — commit one action, advance the turn.
  Kinds: `INVEST` (4 % revenue yield, +1 bp market per 1000 cents),
  `PRICE` (set price index, penalise market above 10000),
  `HIRE` (adds 3000 opex and 1500 revenue per head, max 50),
  `CUT` (reduce opex, pay 15 % severance, lose 1 bp market per 2000 cents),
  `MARKET` (spend cash, +1 bp market per 500 cents).
  `OK action=<id> turn=<t> cash=<c> score=<s>`
* `STEP [n=<k>]` — advance `k` turns (`1..50`), accrue profit, settle bankruptcy.
  `OK turn=<t> cash=<c> revenue=<r> opex=<o> profit=<p>`
* `UNDO [n=<k>]` — void the last `k` committed actions and restore their snapshot.
  `OK reverted=<m> turn=<t> cash=<c> actions=<n>`
* `REPORT` — evaluation verdict.
  `REPORT score=<s> profit=<p> margin_bp=<m> verdict=<V>`
  `STATE cash=.. revenue=.. opex=.. price_bp=.. staff=.. market_bp=.. turn=.. actions=<n>`
* `QUERY [kind=] [min=] [max=] [sort=id|amount|top] [status=ok|void|all] [limit=]`
  emits `ROW id=.. kind=.. amount=.. turn=.. status=OK|VOID` then `END count=<n>`.
* `STATS` — integer rollup over non-void actions:
  `STATS count=.. sum=.. mean=.. median=.. p90=.. max=.. min=.. outliers=..`

## Errors

`ERR SYNTAX`, `ERR MISSING_ARG`, `ERR RANGE`, `ERR UNKNOWN_CMD`, `ERR UNKNOWN_KIND`,
`ERR NOT_INIT`, `ERR ALREADY_INIT`, `ERR BANKRUPT`, `ERR EMPTY`, `ERR NOT_FOUND`.

`mean` is `sum // count` (truncated), `median` averages the two middle values with
integer floor semantics, `p90` uses index `(9*count + 9)//10 - 1`, and an outlier is
any amount strictly greater than `2 * median`.
