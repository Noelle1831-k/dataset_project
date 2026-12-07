# BudgetOptimizerLite Plus — line protocol spec

Every line is a command; EOF or `QUIT` ends the run with exit code 0. Blank
lines are ignored. All money is an integer number of cents. All divisions are
performed on non-negative integers and truncate toward zero.

## Commands
| command | form | success output |
|---|---|---|
| ADD | `ADD <id> <inc|exp> <cat> <amount> <day>` | `OK ADD <id>` |
| UPDATE | `UPDATE <id> <inc|exp> <cat> <amount> <day>` | `OK UPDATE <id>` |
| DEL | `DEL <id>` | `OK DEL <id>` |
| UNDO | `UNDO <n>` | `OK UNDO <applied>` |
| LIMIT | `LIMIT <cat> <cents>` | `OK LIMIT <cat>` |
| LIST | `LIST <inc|exp|all> <lo> <hi>` | rows then `CNT <n>` |
| RANK | `RANK <k>` | rows then `SUM <total>` |
| REPORT | `REPORT` | eleven `KEY value` rows |

## Validation
id: 1..15 chars of `a-z A-Z 0-9 _ -`. category: 1..24 chars of `a-z A-Z 0-9 _`.
kind: `inc` or `exp`. amount: 1..100000000000 cents. day: 1..366.
limit: 0..100000000000 cents (0 clears the limit). k: 1..100.

## Errors (stdout, exit code stays 0)
`ERR E_CMD` unknown command, `ERR E_ARG` arity or integer syntax,
`ERR E_ID` malformed or missing id, `ERR E_DUP` duplicate id, `ERR E_KIND`,
`ERR E_CAT`, `ERR E_AMOUNT`, `ERR E_DAY`, `ERR E_RANGE` lo > hi, `ERR E_CAP`.

## Ordering
LIST: amount desc, then id asc. RANK: spent desc, then category asc.
REPORT median uses the lower median of expense amounts.
