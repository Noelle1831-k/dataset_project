# Board Game Card Tracker (Model B)

A deterministic stdin/stdout collection ledger. Every mutation advances `tick`.
Blank lines are ignored; `EOF`, `EXIT`, or `QUIT` terminates with status 0.
Invalid input always prints exactly one `ERR <CODE>` line and continues.

## Records
`id`, `name`, `folder`, `tag` are 1..31 character tokens using letters, digits, `_`, `-`.
`qty` is 1..999. `value` is 0..9999 integer units per card.
Condition is one of `MINT`, `NEAR_MINT`, `EXCELLENT`, `GOOD`, `PLAYED`.
Condition weights are 1000, 850, 700, 450, 200 basis points.
`score(card) = qty * value * weight // 1000` (non-negative floor division).

## Commands
- `REGISTER id name qty condition folder tag [value]` (value defaults to 10).
- `UPDATE id field value` where field is `qty|condition|folder|tag|value`.
- `REMOVE id`.
- `SEARCH [key=value ...]` with exact filters `id,name,folder,tag,cond`,
  ranges `minqty,maxqty,minvalue,maxvalue`, `sort=id|name|value|qty|cond|score`,
  `order=asc|desc`, and `limit=1..100` (default 100).
- `REPORT` prints collection totals, condition counts, and a top-3 leaderboard.
- `ROLLBACK n` undoes the last `n` successful mutations (1..history length).
- `QUIT` (alias `EXIT`) exits.

## Error codes
`SYNTAX`, `ARG`, `RANGE`, `UNKNOWN`, `DUP`, `NOTFOUND`, `EMPTY`, `STATE`.
