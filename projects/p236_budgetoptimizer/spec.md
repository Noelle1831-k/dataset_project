# BudgetOptimizer — line protocol spec

All amounts are integer cents. Commands are whitespace tokens, case-sensitive.
Unknown/invalid -> `ERR <CODE>` on stdout; engine never exits non-zero.

## State
- income entries: id -> (cents)
- expense entries: id -> (category, cents)
- goals: category -> target cents
- ledger of reversible actions (UNDO pops last)

## Commands
- `INCOME <id> <cents>` -> `OK INCOME <id>` ; id unique across entries, cents int >= 0. errors: ERR SYNTAX, ERR ARGS, ERR DUP, ERR DOMAIN
- `EXPENSE <id> <cat> <cents>` -> `OK EXPENSE <id>` ; cat [a-z0-9_]+ len<=16. ERR SYNTAX / ARGS / DUP / DOMAIN
- `DEL <id>` -> `OK DEL <id>` ; ERR MISSING if no entry
- `SETGOAL <cat> <cents>` -> `OK GOAL <cat> <cents>` ; ERR DOMAIN if cents<=0
- `LIST [cat]` -> `LIST <count> <total_cents>` then per entry sorted by cents desc, then category asc, then id asc: `<id> <kind> <cat|-> <cents>` ; ERR ARGS if >1 token
- `REPORT` -> per category (sorted by spent desc, cat asc): `R <cat> <spent> <goal|0> <pct|-> <status>` status = OVER if goal>0 and spent>goal, MET if goal>0 and spent==goal, UNDER if goal>0 and spent<goal, else NONE; pct = spent/goal*100 rounded half-up to 2dp (literal '-' when no goal). Then `BAL <income> <spent> <balance> <rate>` rate = balance/income*100 2dp (0.00 if income==0).
- `OPTIMIZE <cut_total>` -> greedy selection of expense entries to delete minimizing deletions count for total >= cut_total, tie-break larger cents first then id asc; output `OPT <n> <removed_cents> <remaining_cents>` then each `<id> <cat> <cents>`; ERR DOMAIN if cut_total<=0. If cannot reach -> `OPT IMPOSSIBLE <max_cut>`.
- `SUGGEST <n>` -> top n categories by spent desc (each dedup expenses), output `SUG <count>` then `<cat> <spent> <share_pct>` share = spent/total_spent*100 2dp (0.00 when no spend). ERR DOMAIN if n<=0.
- `UNDO` -> reverts last mutating op. `OK UNDO <OP>` or `ERR UNDO_EMPTY`.
- `STATS` -> `STATS inc=<n> exp=<n> cats=<n> goals=<n> ledger=<n> max=<cents> min=<cents> avg=<avg2dp>` (min/max/avg over all entries; 0 when empty)
- `QUIT`/EOF exits 0. Blank lines ignored.
