# Expense Analyzer — Line Protocol Spec

All amounts are integer cents. All commands read one line from stdin; output is written to stdout.
Blank lines are ignored. `EOF` or `QUIT` terminates with exit code 0. Unknown/invalid input prints
`ERR <CODE>` on stdout and the process continues (exit code stays 0).

## Global limits
- id: positive integer, 1..100000
- category name: 1..16 chars, alphanumeric plus `_`/`-`
- amount: integer cents, 1..100000000
- day: integer 1..31
- budget: integer cents, 0..100000000

## Commands
ADD <id> <category> <amount> <day>      -> `OK ADD <id>`
UPDATE <id> <amount> <day>              -> `OK UPDATE <id>` (keeps category)
DEL <id>                                -> `OK DEL <id>`
BUDGET <category> <cents>               -> `OK BUDGET <category> <cents>`
UNDO                                    -> `OK UNDO <n>` where n is actions reverted (1 or 0 => `OK UNDO 0` if empty)
LIST                                    -> lines `ITEM <id> <category> <amount> <day>` ascending id, then `TOTAL <n> <sum>`
RANK <k>                                -> top-k categories by spend desc, then name asc: `RANK <name> <spend> <budget> <delta>`
REPORT                                  -> `REPORT <total> <categories> <over> <avg>`, then `CAT <name> <spend> <budget> <delta> <pct>` per category (spend desc, name asc), then `TIP <name> <code>`

## Semantics
- store: expenses keyed by id; budgets keyed by category name (default 0).
- ADD duplicate id -> `ERR DUP_ID`; bad field -> `ERR BAD_ARG`; missing fields -> `ERR ARG_COUNT`; unknown command -> `ERR UNKNOWN`.
- UPDATE missing id -> `ERR NO_ID`.
- DEL missing id -> `ERR NO_ID`.
- BUDGET invalid category -> `ERR BAD_CAT`.
- RANK k: 1..50, k > category count -> all categories.
- History: ADD/UPDATE/DEL/BUDGET push inverse actions; UNDO reverts the last action only (single step).
- delta = budget - spend (spend - budget negated); positive delta = under budget.
- pct = floor(spend*10000 / total) when total > 0 else 0 (basis points of total spend).
- TIP code: `OVER` when spend > budget, `NEAR` when 0 < budget and spend*10 >= budget*9 (>=90%), else `OK`; categories with zero budget and spend>0 => `OVER`.
- avg = floor(total / category_count) for categories with spend > 0 else 0.
- over = number of categories with spend > budget.
