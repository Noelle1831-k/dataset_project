# BudgetOptimizerLiteEZ — line protocol specification

Pure stdin -> stdout engine. Blank lines are ignored; the single line `QUIT` or EOF
terminates with exit code 0. Every command is whitespace separated, case sensitive.
All money is integer cents. Output lines never contain trailing spaces.

## State

- entries: unique integer id (1..1000000000), kind `I` (income) or `E` (expense),
  category token (1..15 chars of `[A-Za-z0-9_-]`), amount in cents (1..1000000000),
  day (1..366).
- goals: at most one spending limit per category, limit 1..1000000000.
- history: up to 1000 successful mutations (`ADD`, `UPD`, `DEL`, `GOAL`), LIFO.

## Commands

| command | arguments | success output |
|---|---|---|
| `ADD id kind cat cents day` | 5 args | `OK ADD <id> <entry_count>` |
| `UPD id cents day` | 3 args | `OK UPD <id> <entry_count>` |
| `DEL id` | 2 args | `OK DEL <id> <entry_count>` |
| `GOAL cat limit` | 2 args | `OK GOAL <cat> <limit> <goal_count>` |
| `LIST cat min max` | 3 args, cat may be `ALL` | `LIST <n>` then n rows |
| `RANK n` | 1 arg, 1..100 | `RANK <m>` then m rows |
| `STATS` | none | fixed report block |
| `UNDO` | none | `OK UNDO <remaining_history>` |

`LIST` rows: `<id> <kind> <cat> <cents> <day>` filtered by category (`ALL` = every
category) and inclusive amount window `min <= cents <= max`, ordered by day
ascending then id ascending.

`RANK n` picks the n largest expense entries (kind `E`), ordered by amount
descending then id ascending, and prints `<pos> <id> <cat> <cents>` with pos from 1.

`STATS` prints exactly this block:

```
STATS income <total_income>
STATS expense <total_expense>
STATS net <total_income - total_expense>
STATS counts <income_count> <expense_count>
STATS mean <floor(total_expense / expense_count)>
STATS median <lower median of expense amounts, 0 when none>
STATS goals <goal_count> <over_budget_goal_count>
STATS top <- when no expense, else category> <spent>
BREAK <cat> <spent> <basis points = floor(spent * 10000 / total_expense)>
...
ALERT <cat> <spent> <limit>
...
```

`BREAK` rows are ordered by spent descending then category ascending and appear only
for categories with expense entries. `ALERT` rows appear only when `spent > limit`
(strictly greater) and are ordered by category ascending. `top` ties go to the
lexicographically smaller category.

`UNDO` reverses the most recent successful mutation: `ADD` removes the entry,
`DEL` restores it, `UPD` restores previous cents/day, `GOAL` restores the previous
limit or removes the goal when none existed.

## Error codes (stdout, exit code always 0)

`ERR SYNTAX` bad arity, unknown command or non-numeric token;
`ERR BAD_ID` parsed id outside 1..1000000000;
`ERR ID_EXISTS` duplicate id on `ADD`;
`ERR ID_MISSING` unknown id on `UPD`/`DEL`;
`ERR BAD_KIND` kind not exactly `I` or `E`;
`ERR BAD_CAT` category invalid (also used for a bad `LIST` category);
`ERR BAD_AMOUNT` cents outside 1..1000000000;
`ERR BAD_DAY` day outside 1..366;
`ERR BAD_LIMIT` goal limit outside 1..1000000000;
`ERR BAD_RANGE` `LIST` min/max non-numeric, negative, above 1000000000 or min > max;
`ERR BAD_N` `RANK` n outside 1..100;
`ERR CAPACITY` entry, goal or history capacity exhausted;
`ERR NOTHING` `UNDO` with empty history.

Failed commands never mutate state and never push history. `LIST ALL 0 1000000000`
is the canonical full scan. Integer division is floor division on non-negative
values only; `net` is the only value that may be negative.
