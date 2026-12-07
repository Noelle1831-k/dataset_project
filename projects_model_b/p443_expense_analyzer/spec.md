# Expense Analyzer -- Model B specification

## Purpose

A deterministic, offline expense ledger for category budgets. Every amount is an
integer number of cents. The engine consumes one command per line from stdin and
emits canonical lines to stdout. Blank lines are ignored. `EXIT` or `QUIT` ends
the session with status 0; EOF also ends it. Invalid input never terminates the
process and is reported as `ERR <CODE>`.

## Tokens

* `id`: 1..16 ASCII letters, digits or underscores, normalized to lowercase.
* `category`: 1..20 ASCII letters, digits or underscores, normalized to lowercase.
* `amount` / `limit`: integer `0..1000000000` (cents).
* `steps`: integer `1..1000`.
* `k`: integer `1..10000`.

## Commands

| Command | Grammar | Success output |
|---|---|---|
| REGISTER | `REGISTER <id> <category> <amount>` | `OK REGISTER id=<id> count=<n>` |
| UPDATE | `UPDATE <id> <category> <amount>` | `OK UPDATE id=<id> count=<n>` |
| REMOVE | `REMOVE <id>` | `OK REMOVE id=<id> count=<n>` |
| BUDGET | `BUDGET <category> <limit>` | `OK BUDGET category=<cat> limit=<n>` |
| ROLLBACK | `ROLLBACK <steps>` | `OK ROLLBACK steps=<actual> count=<n>` |
| REPORT | `REPORT` or `REPORT <category>` | detail, summary and stats lines |
| LEADERBOARD | `LEADERBOARD <k>` or `LEADERBOARD <k> <category>` | rank lines and summary |
| EXIT / QUIT | exact command, no arguments | `BYE` |

Mutation commands record one inverse journal entry. `ROLLBACK n` undoes at most
`n` recent mutations, newest first, and reports the number actually undone.

## Budget policy

For a category with a budget, `remaining = limit - spend` and status is `UNDER`,
`EXACT` or `OVER`. Without a budget, `limit=-1`, `remaining=0` and status is
`UNBUDGETED`. After a mutation, if a budgeted category has `spend > limit`, the
engine appends `ALERT category=<cat> over=<spend-limit>`.

`REPORT` prints category rows in ascending category order:

```
REPORT category=<cat> spend=<n> limit=<n> remaining=<n> status=<word>
SUMMARY categories=<n> total_spend=<n> total_limit=<n> over=<n> under=<n> exact=<n> unbudgeted=<n>
STATS count=<n> mean=<n> median=<n> p90=<n>
```

`REPORT <category>` emits the same shapes for that category only, and returns
`ERR NOT_FOUND` when the category has neither expenses nor a budget. Statistics
are integer-only: mean is floor division, even median is the floor of the two
middle values, p90 uses the ascending rank `ceil(0.90*n)-1`.

`LEADERBOARD k [category]` sorts by amount descending, then id ascending. It
prints up to k lines and a final summary. `share_bp` is the selected total as
basis points of all recorded spending, floored:

```
RANK pos=<i> id=<id> category=<cat> amount=<n>
LEADERBOARD count=<n> amount=<n> share_bp=<n>
```

## Error codes

`SYNTAX`, `UNKNOWN_COMMAND`, `BAD_ARG`, `BAD_ID`, `BAD_CATEGORY`, `BAD_AMOUNT`,
`BAD_STEPS`, `BAD_K`, `EXISTS`, `NOT_FOUND`. Every error line is followed by
continued processing, so a valid recovery command works normally.
