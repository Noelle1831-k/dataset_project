# Financial Expense Analyzer — Line Protocol Spec

All money values are integer cents. All arithmetic is exact integer arithmetic.
Input is read line by line from stdin; tokens are separated by spaces/tabs.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.

## Errors

Every error is printed on stdout as `ERR <CODE>` and the exit code stays 0:
`ERR SYNTAX` (unknown command / wrong token count / malformed integer),
`ERR ARG` (integer out of range), `ERR DUP` (duplicate expense id),
`ERR NOENT` (unknown expense id), `ERR CAT` (bad category token),
`ERR UNDO` (undo stack empty). A rejected command never mutates state.

## Commands

`ADD <id> <CAT> <amount> <day>`
id 1..1000000, CAT is 1..12 chars of `A`-`Z`, amount 0..100000000, day 1..365.
On success prints `OK ADD <id>`. Duplicate id -> `ERR DUP`.

`UPD <id> <amount>` — replaces the amount of an existing expense, prints `OK UPD <id>`.

`DEL <id>` — removes an expense, prints `OK DEL <id>`.

`BUDGET <CAT> <limit>` — sets/replaces the monthly limit for a category
(limit 0..100000000), prints `OK BUDGET <CAT> <limit>`.

`UNDO` — reverts the most recent successful mutation (ADD/UPD/DEL/BUDGET),
prints `OK UNDO <KIND>` where KIND is the reverted command name. Empty -> `ERR UNDO`.

`LIST <CAT>` — header `LIST <CAT> <count>` then one line per expense
`<id> <amount> <day>`, ordered by amount descending then id ascending.

`TOP <k>` — k 1..100. Header `TOP <k> <shown>` where shown = min(k, expense count),
then `<id> <CAT> <amount>` ordered by amount descending then id ascending.

`REPORT` — header `REPORT <cat_count>`, then for every category that has an
expense or a budget, in ascending lexicographic order:
`REPORT <CAT> <spent> <limit|-> <remaining|-> <pct_bp> <state>`
where remaining = limit - spent (may be negative), pct_bp = floor(spent*10000/limit)
with 0 when limit is 0, and state is `OVER` (spent > limit), `UNDER`
(spent < limit), `OK` (equal) or `NONE` (no budget set; limit/remaining/pct render `-`).
Final summary line: `TOTAL <spent_all> <limit_all_set> <over_category_count>`.

`STATS` — one line:
`STATS count=<n> total=<t> mean=<m> median=<md> max=<mx> min=<mn> over=<o> cats=<c>`
mean = floor(total/count), median = sorted[n-1)/2] (lower median for even n),
max/min/mean/median are 0 when empty, over = categories whose spent > limit,
cats = distinct categories holding expenses.

## Determinism

No clocks, no randomness, no external files. Tie-breaks are always explicit:
numeric primary key first, then ascending integer id or lexicographic category.
