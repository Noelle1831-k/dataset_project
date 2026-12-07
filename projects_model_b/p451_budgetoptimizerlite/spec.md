# BudgetOptimizerLite — Model-B cohort spec

Headless stdin -> stdout line protocol. Money is integer cents; utilisation is
integer basis points (`floor(spent * 10000 / limit)`), so every language agrees
bit-for-bit. Blank lines are ignored, `EXIT` / `QUIT` / EOF terminate with 0.

## Envelope model
`id` = 1..16 chars of `a-z`, `0-9`, `_`. `limit` = 1..100000000 cents.
`spent` starts at 0. Status: `OVER` when `spent > limit`; `NEAR` when the
utilisation is >= 9000 bps (and not over); otherwise `OK`.

## Commands
- `REGISTER <id> <limit>` -> `OK REGISTER id=<id> limit=<l> spent=0`
- `SPEND <id> <amount>` -> `OK SPEND id=<id> amount=<a> spent=<s> remaining=<r> util=<bps> status=<st>`
  plus `ALERT over id=<id> over_by=<s-l>` on the first crossing into `OVER`.
- `ADJUST <id> <delta>` -> `OK ADJUST id=<id> limit=<l2> delta=<d> util=<bps> status=<st>`
  rejected with `ERR BUDGET_BELOW_SPEND` when `limit + delta < spent`.
- `REMOVE <id>` -> `OK REMOVE id=<id> limit=<l> spent=<s>`
- `ROLLBACK <steps>` -> `OK ROLLBACK steps=<n> envelopes=<cnt> depth=<d>`
- `FILTER <mode> [min_bps] [max_bps]` mode in `ALL|OK|NEAR|OVER`;
  header `OK FILTER mode=<m> min=<a> max=<b> count=<n>` then rows sorted by
  utilisation descending and id ascending: `ROW id=.. limit=.. spent=.. util=.. status=..`
- `REPORT` -> `SUMMARY ...`, `STATS mean/median/p90/max/min` over spent values,
  and up to three `TOP k=<i> id=.. util=.. spent=..` lines.

## Errors (always exit code 0)
`ERR SYNTAX <usage>`, `ERR BAD_ARG <field>`, `ERR UNKNOWN_CMD <head>`,
`ERR DUP_ID <id>`, `ERR NO_ID <id>`, `ERR BUDGET_BELOW_SPEND <id>`,
`ERR ROLLBACK_RANGE <n>`. Malformed commands never mutate state; every
mutation pushes a pre-state snapshot so `ROLLBACK n` restores it exactly,
including the alert counter.
