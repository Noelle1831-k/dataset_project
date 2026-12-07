# SavingsPlanner (Model-B cohort) — Line Protocol Spec

Deterministic, headless `stdin -> stdout` engine. All money is **integer cents**,
all ratios are **integer basis points (bp, 0..10000)** with floor division on
non-negative operands only. No floats are used anywhere.

## Session rules

* One command per line. Blank lines are ignored.
* `EOF`, `EXIT` and `QUIT` terminate with exit code `0`.
* Any malformed/invalid input prints one `ERR <CODE>` line and exits `0` for that
  command; the session continues with the next line.
* Commands are `VERB key=value ...`; keys are case-sensitive, values are single
  tokens (no spaces, no quoting).

Error codes: `SYNTAX`, `TYPE`, `RANGE`, `UNKNOWN`, `DUP_ID`, `NOT_FOUND`,
`NO_HISTORY`, `EMPTY`.

## Commands

### `INCOME id=<txn> amount=<cents> category=<name>`
Adds income to the plan. `amount` must be an integer with `amount > 0` and `<= 10000000`.
`category` is 1..24 chars. Duplicate `id` (across INCOME and EXPENSE) is
`ERR DUP_ID`.

Output: `OK INCOME id=<id> amount=<amt> total_income=<ti> net=<net>`

### `EXPENSE id=<txn> amount=<cents> category=<name>`
Same validation as INCOME, subtracts from net.

Output: `OK EXPENSE id=<id> amount=<amt> total_expense=<te> net=<net>`

### `GOAL id=<gid> target=<cents> due=<day>`
Registers a savings goal. `target > 0` (`<= 10000000`), `due >= 0` (integer day index).
Duplicate goal id is `ERR DUP_ID`.

Output: `OK GOAL id=<id> target=<t> due=<d> status=<status>`

### `FUND id=<gid> amount=<cents>`
Allocates money into a goal. `amount > 0`. Goal must exist.
`funded` may exceed `target`; progress is capped at `10000` bp and `gap` floors at 0.

Output: `OK FUND id=<id> amount=<a> funded=<f> progress_bp=<bp> status=<st>`
followed by one `ALERT THRESHOLD id=<id> bp=<threshold>` line for each
threshold in `{5000, 9000}` that the goal newly reaches (previous bp strictly
below, new bp at or above).

### `REPORT id=<gid>` / `REPORT scope=<all|goals>`
Per-goal line:
`REPORT id=<id> target=<t> funded=<f> gap=<g> progress_bp=<bp> status=<st> due=<d>`

Aggregate line:
`SUMMARY goals=<n> target=<sumt> funded=<sumf> gap=<sumg> progress_bp=<bp> mean_bp=<mbp> median_bp=<med> complete=<n> net=<net> income=<i> expense=<e> top_expense=<cat|none> top_expense_amount=<amt>`

`progress_bp` aggregate = `(sumf * 10000) // sumt` or `0` when `sumt == 0`.
`mean_bp` / `median_bp` are floor means over per-goal bp (median of even-length
sample is the floor mean of the two middle values).

### `LEADERBOARD sort=<progress|gap|due|id> top=<n> [status=<status>] [min_bp=<n>]`
Header: `LEADERBOARD sort=<s> top=<n> count=<c>`
Rows, `r` starting at 1:
`RANK <r> id=<id> progress_bp=<bp> gap=<g> due=<d>`

Ordering is total and deterministic: primary key (`progress` desc, `gap` asc,
`due` asc, `id` asc) then goal id ascending always. `top >= 1`; `count` is the
number of goals passing the filters, and at most `top` rows print.

### `ROLLBACK n=<k>`
Reverts the last `k` state-mutating commands (INCOME/EXPENSE/GOAL/FUND) by
restoring journal snapshots. `k >= 1`. Fewer than `k` snapshots is
`ERR NO_HISTORY`.

Output: `ROLLBACK n=<k> restored=<k> goals=<gn> net=<net>`

## Goal status

* `COMPLETE` — `progress_bp >= 10000`
* `ACTIVE` — `0 < progress_bp < 10000`
* `IDLE` — `progress_bp == 0`

Statuses are exactly the tokens `COMPLETE`, `ACTIVE`, `IDLE`.

## Journal bounds

Goal capacity 128, transaction capacity 512, journal depth 96, category
capacity 48. Capacity overflow reports `ERR RANGE`.
