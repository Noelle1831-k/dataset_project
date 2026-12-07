# BudgetOptimizerLite — CLI Specification

All amounts are integer **cents** (1 unit = 0.01 currency). No floats anywhere.
Input is read line by line from stdin. Blank lines and lines whose first
non-space token is `#` are ignored. `QUIT` or EOF terminates with exit code 0.

## Entities

An *entry* is a budget envelope record:

| field    | type   | meaning                                    |
|----------|--------|--------------------------------------------|
| id       | string | 1..24 chars of `[A-Za-z0-9_-]`, unique     |
| kind     | string | `income` or `expense` (case-insensitive in) |
| amount   | int    | 0..100000000 cents (non-negative)          |
| cat      | string | category tag, 1..24 alnum chars            |
| goal     | int    | 0..100000000 cents target for the category |
| prio     | int    | 1..100 priority weight                     |

`goal` and `prio` default to `0` and `50` when omitted.

## Commands

```
ADD <id> <kind> <amount> <cat> [goal] [prio]
SET <id> <field> <value>          field in {kind,amount,cat,goal,prio}
DEL <id>
UNDO <steps>                      steps 1..64
LIST <kind|ALL|*|cat>             sorted by id ascending; a non-kind token
                                  is treated as a category name
RANK <kind|ALL|*> <topN>          deterministic ranking, topN 1..64
STATS                             aggregate report line block
    ```

Every successful mutation prints one line:

```
OK ADD <id> <count>
OK SET <id> <count>
OK DEL <id> <count>
OK UNDO <steps> <count>
```

`count` is the number of entries currently stored. History pushes an
inverse record for every accepted mutation, so `UNDO k` replays the last k
mutations in reverse order (an undo of a delete restores the entry with its
exact prior fields). History depth is capped at 128 records; when full the
oldest record is dropped.

### Listing

`LIST` emits one line per entry, sorted by `id` using byte-wise
ascending order:

```
ENTRY <id> <kind> <amount> <cat> <goal> <prio> <balance>
```

where `balance = amount - goal` for expense (remaining head-room) and
`amount` for income. A kind or `ALL` selection ends with `TOTAL <n>`; a
category selection ends with `SUBCAT <cat> <n>`.

### Ranking

Score used for ordering, computed with exact integer arithmetic:

```
score = base * 100 + prio
base  = expanse categories: amount + goal      income: amount
```

Ordering is: `score` descending, then `id` ascending. `RANK` prints at most
`topN` rows:

```
RANK <pos> <id> <kind> <amount> <cat> <goal> <prio> <score>
```

and terminates with `RANKED <shown> <n>`.

### Statistics

`STATS` prints exactly five lines:

```
BAL <incomeTotal> <expenseTotal> <net> <balance>
GOALS <overGoalCount> <goalSum> <goalCovered>
AVG <avgExpense> <avgIncome>
MED <medianExpense> <medianIncome>
TOP <cat> <catTotal> <shareBp>
```

- `net = incomeTotal - expenseTotal`, `balance = net` clamped at 0.
- `goalSum` sums `goal` over expense entries; `goalCovered` sums `amount` for
  expense entries whose `(amount * 10000) / goal >= 10000` when `goal > 0`.
  `overGoalCount` counts expense entries with `goal > 0` and `amount > goal`.
- `avgExpense` = total expense / expense-count (floor). `avgIncome` likewise.
  `MED` is the lower median (index `(n-1)/2` for `n>0`), 0 when empty.
- `TOP` picks the category with the largest expense total; ties resolved by
  category name ascending. Share is integer basis points
  `shareBp = (catTotal * 10000) / expenseTotal`, 0 when expenseTotal == 0.
  When there is no expense at all, `TOP - 0 0`.

## Errors

Any malformed or invalid command prints exactly one line

```
ERR <CODE>
```

and does **not** mutate state. Exit code stays 0. Codes:

| code       | cause                                             |
|------------|---------------------------------------------------|
| `SYNTAX`   | wrong argument count / unknown command / bad token |
| `ID`       | invalid identifier format                         |
| `DUP`      | ADD with an existing id                           |
| `MISSING`  | DEL / SET on unknown id                            |
| `KIND`     | bad kind token                                    |
| `FIELD`    | unknown SET field or bad value                     |
| `RANGE`    | amount/goal/prio/topN/steps out of range           |
| `ARG`      | topN or steps not an integer                      |

Unknown ids never crash. A failed command is never undoable.
