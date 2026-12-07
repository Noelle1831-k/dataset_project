# Sales Territory Planner (Model B)

Line-oriented stdin/stdout engine. Blank lines are ignored. Commands and keys are
case-insensitive. `EXIT` or `QUIT` terminates with status 0; EOF also exits 0.

## Values

- `id`, `region`, `segment`, `product`: 1..32 chars from `A-Z a-z 0-9 _ -`,
  canonicalized to upper case.
- `rep`: same alphabet, 1..24 chars, canonicalized to lower case.
- `quota`, `revenue`, `customers`: decimal integers in `0..1,000,000,000`.
- `share`: market-share basis points in `0..10000`.
- `k`: positive integer in `1..100`; default 5.
- `n`: positive integer in `1..1000`; default 1. History depth is capped at 200.

## Derived integers

`attainment_bps = min(revenue * 10000 / quota, 10000)` when quota is nonzero,
otherwise 0 (floor division). `customer_bps = min(customers * 100, 10000)`.
`score = (attainment_bps * 50 + share * 25 + customer_bps * 25) / 100`, floor.
Coverage is `LOW` for score < 4000, `STRONG` for score >= 7000, else `BALANCED`.

## Commands

- `REGISTER id= region= segment= product= quota= rep= [revenue=] [customers=] [share=]`
  Creates an active territory. Duplicate active IDs fail. Success emits
  `OK REGISTER ID=... SCORE=... COVERAGE=...`.
- `UPDATE id= field=...` Updates one or more of `quota revenue customers share rep`.
  Success emits `OK UPDATE ID=... SCORE=... COVERAGE=...`.
- `REMOVE id=` Deactivates an existing territory and emits `OK REMOVE ID=...`.
- `ROLLBACK [n=]` Restores the registry snapshot from `n` successful mutations ago.
  Emits `OK ROLLBACK N=...`. No history or excessive `n` emits `ERR EMPTY`.
- `LEADERBOARD [k=] [region=] [segment=] [product=] [min_score=]` Filters active
  territories and ranks by score desc, attainment desc, revenue desc, ID asc.
  Emits `OK LEADERBOARD N=...`, then one
  `RANK=... ID=... SCORE=... ATTAINMENT_BPS=... REVENUE=... CUSTOMERS=... SHARE=...`
  line per result. No match emits `ERR EMPTY`.
- `REPORT` Emits one aggregate line:
  `OK REPORT N= QUOTA= REVENUE= CUSTOMERS= ATTAINMENT_BPS= MEAN_SCORE= MEDIAN_SCORE= P90_SCORE= LOW_COVERAGE= HISTORY=`.
- `EXIT` / `QUIT` Terminates.

## Errors

All errors are one `ERR <CODE>` line and never terminate the process:
`SYNTAX` (bad command/token/key), `ARG` (missing/non-numeric argument),
`RANGE` (numeric outside its bounds), `DUP` (duplicate active ID),
`NOTFOUND` (unknown ID), `EMPTY` (no matching data/history).

Every successful mutation records a pre-change snapshot (latest 200 kept).
