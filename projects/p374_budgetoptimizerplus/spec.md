# BudgetOptimizerPlus — Line Protocol Specification

All input is read line by line from stdin. Blank and whitespace-only lines are ignored.
Every successful command prints one or more `OK`/data lines. Every invalid command prints
exactly one `ERR <CODE>` line and does not change state. `QUIT` or EOF exits with status 0.

## State
- `balance` — starting funds in integer cents, fixed once by SETUP.
- `expenses[id]` — `{category, amount cents, day 1..365}`.
- `budgets[category]` — hard monthly cap in cents (0 removes the cap).
- `goals[id]` — `{target cents, monthly cents, saved cents}`.
- A single undo stack records every mutation; UNDO reverts the most recent one.

## Commands
| Command | Syntax | Success output |
|---|---|---|
| SETUP | `SETUP <balance>` | `OK SETUP <balance>` |
| ADD | `ADD <id> <cat> <amount> <day>` | `OK ADD <id> <cat_spend>` (+ `WARN OVER ...` when capped category exceeded) |
| UPD | `UPD <id> <amount> <day>` | `OK UPD <id> <cat_spend>` (+ warning) |
| DEL | `DEL <id>` | `OK DEL <id>` |
| BUDGET | `BUDGET <cat> <limit>` | `OK BUDGET <cat> <limit>` (0 deletes the cap) |
| GOAL | `GOAL <id> <target> <monthly>` | `OK GOAL <id> <months_to_target>` |
| SAVE | `SAVE <id> <amount>` | `OK SAVE <id> <saved> <pct_bp> <SAVING|DONE>` |
| UNDO | `UNDO` | `OK UNDO <KIND> <id>` |
| REPORT | `REPORT LIST [cat]` | `E <id> <cat> <amount> <day>` lines then `TOTAL <count> <sum>` |
| REPORT | `REPORT RANK <k>` | `R <pos> <cat> <total> <count>` lines then `END <shown>` |
| REPORT | `REPORT STATS` | `STATS ...` then `REMAIN ...` then `BUDGETS ...` |
| REPORT | `REPORT GOALS` | `G <id> <saved> <target> <pct> <months_left>` lines then `SUM ...` |
| REPORT | `REPORT REC` | `REC <pos> <cat> <over> <limit>` lines then `POTENTIAL <sum>` |
| QUIT | `QUIT` | no output, exit 0 |

## Determinism rules
- IDs are integers `1..1000000`; categories are `1..16` chars of `[a-z0-9_-]`.
- Money is integer cents; all division is floor division on non-negative integers.
- LIST sorts by `(day asc, id asc)`. RANK sorts by `(total desc, category asc)`.
- GOALS sorts by exact progress ratio `saved/target` desc via cross multiplication, then id asc.
- STATS median for an even count is `(lower_middle + upper_middle) // 2`; avg is `total // count`.
- Percent progress is `min(10000, saved * 10000 // target)` basis points.
- Recommended cuts are overspent capped categories, sorted `(over desc, category asc)`, top 3;
  `POTENTIAL` sums every overspend.

## Errors
`ERR ARGS`, `ERR ARG`, `ERR RANGE`, `ERR NOINIT`, `ERR ALREADY`, `ERR DUP`, `ERR NOENT`,
`ERR UNKNOWN`, `ERR MODE`, `ERR EMPTY`. Out-of-range money, day, id, target or monthly values
never crash the engine; they return `ERR RANGE` and execution continues.
