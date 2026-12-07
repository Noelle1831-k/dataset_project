# p118_financial_planner — Model-B spec

Line protocol on stdin; one command per line, tokens separated by whitespace.
Arguments are `key=value` pairs; duplicate keys and unknown keys are `ERR BAD_ARG`/`ERR BAD_SYNTAX`.
All money is integer cents; no floating point anywhere. Every invalid input prints `ERR <CODE>`
and keeps the process alive with exit code 0. Blank lines are ignored; `EXIT`/`QUIT`/EOF stop the loop.

## Commands
- `ACCOUNT id=<id> name=<name> type=<checking|savings|credit|investment> [open=<day>]` -> `OK ACCOUNT ...`
- `BUDGET cat=<cat> limit=<cents 1..1e8>` -> `OK BUDGET ...` (upsert, journaled)
- `ENTRY id=<id> acct=<account> kind=<expense|income> cat=<cat> amt=<cents> day=<0..100000>`
  -> `OK ENTRY ...`, plus `ALERT BUDGET_EXCEEDED` when category spend strictly exceeds its limit.
- `GOAL id=<id> name=<name> target=<cents> by=<day>` -> `OK GOAL ...`
- `FUND goal=<id> amt=<cents>` -> `OK FUND goal=.. amt=.. funded=.. progress_bp=..`,
  plus `ALERT GOAL_MET` only when the goal crosses from OPEN to MET.
- `REMOVE id=<id> kind=<account|entry|goal>` -> `OK REMOVE kind=.. id=..` (journaled deletion;
  a later `ROLLBACK` restores the deleted record exactly).
- `REPORT period=<all|range:LO:HI|tail:N>` -> one `REPORT` summary line with integer statistics.
- `LEADERBOARD metric=<spend|util|funded> [k=<n>]` -> header plus ranked rows.
- `ROLLBACK n=<k>` -> replay the last k journal records backwards; `ERR EMPTY` on an empty journal.

## Determinism rules
- Budget utilisation `spend * 10000 // limit`; over-budget iff `spend > limit` (never `>=`).
- Savings rate is computed on magnitudes and re-signed, so C/C++/JS/Python agree for negatives.
- Medians floor the mean of the two centre values; p90 uses nearest-rank `((n-1)*90)//100`.
- Sorting is descending by value, then ascending byte-order on the key (category or goal id).
- `ROLLBACK` restores exact prior snapshots, including deletion of newly created entities.
