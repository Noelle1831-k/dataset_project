# Data Summarizer — line protocol CLI

One command per input line. Blank lines are ignored. `EOF` or `QUIT` ends the
program with exit code 0. Every malformed or impossible request prints exactly
`ERR <CODE>` on stdout and keeps the process alive with the previous state.

## Data model

A dataset is a named bag of records in insertion order. Each record has an
integer id (1, 2, 3, ... unique per dataset, never reused after rollback except
through UNDO), a `name` identifier, a categorical `group` identifier and an
integer `value` in `[-1000000000, 1000000000]`. Identifiers are at most 24
characters and use only `A-Z a-z 0-9 _`, starting with a letter or `_`.
Limits: 32 datasets, 2000 records per dataset.

## Commands

| Command | Success output |
| --- | --- |
| `CREATE <ds>` | `OK CREATED <ds>` |
| `ADD <ds> <name> <group> <value>` | `OK ADDED <id>` |
| `UPDATE <ds> <id> <field> <value>` | `OK UPDATED <id> <field>` |
| `DEL <ds> <id>` | `OK DELETED <id>` |
| `UNDO [count]` | `OK UNDO <count>` followed by `UNDO <id> <field>` lines |
| `LIST <ds> [group]` | `OK LIST <n>`, `ROW <id> <name> <group> <value>` lines, `END` |
| `RANK <ds> <k> [group]` | `OK RANK <n>`, `RANK <pos> <id> <name> <value>` lines, `END` |
| `SUMMARY <ds>` | `OK SUMMARY <ds> count=<c> sum=<s> min=<mn> max=<mx> mean=<m> median=<md> mode=<mo> range=<r>` |
| `GROUPS <ds>` | `OK GROUPS <d>`, `GROUP <name> <count> <pct_bp>` lines, `END` |
| `QUIT` | nothing, exit 0 |

`UPDATE` accepts `name`, `group` or `value`. `UNDO` takes an optional positive
count; when more steps are requested than recorded, every recorded step is
rolled back (success, not an error). `RANK` sorts by value descending then id
ascending and clamps `k` to the number of matching records. `SUMMARY` on an
empty dataset yields `ERR NO_DATA`. `GROUPS` on an empty dataset yields
`ERR NO_DATA`; group rows are sorted by count descending then group name
ascending.

## Integer-exact statistics

`sum`, `min`, `max`, `range`, `mode` are plain integers. `mean` and `median`
are scaled by 100 and truncated toward zero, printed with exactly two
decimals using manual digit formatting (no floating point). `mode` is the most
frequent value, smaller value wins ties. `pct_bp` is
`count * 10000 / total` floored (non-negative operands only).

## Error codes

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR NO_DS`, `ERR EXISTS`, `ERR NO_ID`,
`ERR BAD_FIELD`, `ERR NO_HISTORY`, `ERR NO_DATA`, `ERR FULL`, `ERR TOO_MANY`.
Unknown commands report `ERR SYNTAX`.
