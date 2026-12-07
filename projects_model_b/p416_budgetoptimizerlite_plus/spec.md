# BudgetOptimizerLite Plus - Model-B CLI Contract

All money is a non-negative integer number of cents. The protocol is UTF-8 text,
one command per line, stdin to stdout. Blank lines are ignored. `EXIT`, `QUIT`,
or end of input terminates with status 0. Errors print one `ERR <CODE>` line and
never terminate the session.

## Lexical rules

- A command is the first whitespace-separated token, case-insensitive.
- Every remaining token is exactly `key=value`; keys are lowercase and unique.
- Integers are decimal, optionally signed, in `[-1000000000000, 1000000000000]`.
- IDs are 1-24 characters from `A-Z a-z 0-9 _ -`; categories are 1-20 of the same.
- `kind` is `expense` or `income`, case-insensitive.

Error codes: `E_SYNTAX` malformed command/token, `E_ARG` missing/unknown/duplicate
argument, bad enum or out-of-range value, `E_TYPE` malformed integer,
`E_DUP` duplicate plan id, `E_NOT_FOUND` unknown plan, `E_EMPTY` no rollback state.

## Commands

`REGISTER id=<id> income=<cents> goal=<cents>`
Creates a plan. Both amounts are non-negative. A duplicate id is `E_DUP`.
Output: `OK REGISTER id=<id> income=<n> goal=<n>`

`RECORD id=<id> kind=<expense|income> category=<cat> amount=<positive cents>`
Appends a ledger entry. Output:
`OK RECORD id=<id> seq=<n> kind=<kind> category=<cat> amount=<n>`

`UPDATE id=<id> [income=<cents>] [goal=<cents>]`
Changes at least one field of an existing plan.
Output: `OK UPDATE id=<id> income=<n> goal=<n>`

`REMOVE id=<id>`
Deletes a plan and its ledger. Output: `OK REMOVE id=<id>`

`REPORT id=<id>`
Outputs a summary followed by one ascending category row per non-empty expense
category. Income total includes the base income and all income entries.

`RANK metric=<remaining|expenses|savings|utilization> [limit=<1..100>] [order=<asc|desc>] [min=<n>] [max=<n>]`
Top-K leaderboard, default limit 5 and descending order. Optional bounded range
filters metric values. Values sort descending (or ascending); ties sort by id
ascending. Output `RANK count=<n> metric=<m> limit=<k>` then rows
`RANK rank=<r> id=<id> metric=<m> value=<v>`.

`ROLLBACK [steps=<1..20>]`
Restores snapshots captured before successful mutations; default one step.
Output `OK ROLLBACK requested=<n> restored=<n> revision=<n>`.

## Report formulas

`income = base_income + sum(income entries)`
`expenses = sum(expense entries)`
`remaining = income - expenses`
`savings = min(max(remaining,0), goal)` when goal > 0, otherwise `max(remaining,0)`
`progress_bp = 10000` when goal is zero, else `savings*10000 // goal` (capped at 10000)
`utilization_bp = 0` when income is zero, otherwise `expenses*10000 // income`

Status: `over` if expenses exceed income (including zero income with expenses);
`empty` if income and expenses are both zero; `goal_met` if the savings target is
reached; `warning` at utilization >= 8000 basis points; otherwise `ok`.
