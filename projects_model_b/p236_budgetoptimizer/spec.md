# BudgetOptimizer — Model-B line protocol specification

All money values are integer **cents**. All computations use exact integer
arithmetic with non-negative floor division; there is no floating point.
The program reads one command per line from stdin, writes one or more result
lines to stdout, ignores blank lines, and exits `0` on `EOF`, `EXIT`, `QUIT`.
Every invalid command prints exactly one `ERR <CODE>` line and the process
keeps running (exit code stays `0`).

## State

* `income` — total recorded monthly income (cents, non-negative integer).
* ordered category registry — `name -> (budget, spent, expense_count)`.
* mutation journal — one snapshot entry per successful state change.

Names are 1..20 characters from `[A-Za-z0-9_-]` and are case-sensitive.

## Commands

| Command | Syntax | Notes |
|---|---|---|
| `CATEGORY` | `CATEGORY <name> <budget>` | budget `0..10000000000`; duplicate name is `ERR DUP` |
| `EXPENSE` | `EXPENSE <name> <amount> <day>` | amount `1..10000000000`, day `1..31`; unknown name is `ERR UNKNOWN` |
| `INCOME` | `INCOME <amount>` | amount `1..100000000000`; adds to total income |
| `UPDATE` | `UPDATE <name> <budget>` | replaces the budget, keeps spend history |
| `REMOVE` | `REMOVE <name>` | deletes the category and its expenses |
| `FILTER` | `FILTER [cat=N] [min=C] [max=C] [status=S] [sort=K] [top=T]` | scans categories |
| `LEADERBOARD` | `LEADERBOARD [top=K] [metric=M]` | `metric` is `overspend` (default), `spent` or `util` |
| `REPORT` | `REPORT` | aggregate summary plus up to five `ADVICE` rows |
| `ROLLBACK` | `ROLLBACK steps=<n>` | reverts the last `n` journal entries |
| `EXIT` / `QUIT` | — | exits `0`; `EOF` does the same |

## Derived values

* `util` — utilization in basis points: `spent * 10000 / budget` (floor);
  when `budget == 0` it is `0` if `spent == 0`, otherwise `10000`.
* `status` — `under` when `spent < budget`, `exact` when equal, `over` above.
* `overspend` — `max(0, spent - budget)`.

## Output grammar

```
OK CATEGORY name=<n> budget=<b>
OK EXPENSE name=<n> amount=<a> day=<d> spent=<s> remaining=<r> status=<st>
OK INCOME total=<i> entries=<e>
OK UPDATE name=<n> budget=<b> spent=<s> status=<st>
OK REMOVE name=<n> cats=<c>
RESULT count=<n>
ROW name=<n> budget=<b> spent=<s> util=<u> status=<st> count=<c>
RANK <pos> name=<n> value=<v> spent=<s> budget=<b> util=<u>
REPORT cats=<n> income=<i> budget=<b> spent=<s> remaining=<r> util=<u> median=<m> p90=<p> over=<o>
ADVICE name=<n> overspend=<x> cut=<x>
OK ROLLBACK steps=<n> cats=<c> income=<i>
ERR SYNTAX | ERR ARG | ERR RANGE | ERR UNKNOWN | ERR DUP | ERR EMPTY
```

`remaining` after `EXPENSE` is `max(0, budget - spent)`. `FILTER`/`LEADERBOARD`
emit `RESULT count=0` (and nothing else) when no category matches. Sorting is
descending for numeric keys and ascending for `name`; every tie breaks on
`name` ascending. `REPORT` median/p90 are integer nearest-rank statistics over
category budgets (`median` averages the two middle values with floor division),
and `over` counts overspent categories. `ADVICE` lists overspent categories
sorted by overspend descending, then name, capped at five.
