# Board Game Art Designer CLI

A deterministic stdin-to-stdout art-asset ledger. Lines are whitespace-separated commands and
`key=value` fields. Blank lines and `EXIT`/`QUIT` terminate processing cleanly with exit code 0.

## Commands
- `REGISTER id=<id> kind=<kind> palette=<0..255> complexity=<1..100> score=<0..1000> [status=<status>]`
- `UPDATE id=<id> [palette=..] [complexity=..] [score=..] [status=..]` (at least one field)
- `REMOVE id=<id>`
- `ROLLBACK id=<id> [steps=<1..8>]`
- `FILTER [kind=..] [status=..] [min_score=..] [max_score=..] [sort=id|score|complexity] [order=asc|desc]`
- `LEADERBOARD [n=<1..20>] [kind=..] [status=..]`
- `REPORT`
- `INSPECT id=<id>`

Kinds: `BOARD CARD TOKEN TILE DIE`. Statuses: `DRAFT REVIEW APPROVED ARCHIVED`.
Legal transitions: DRAFT->REVIEW; REVIEW->DRAFT|APPROVED; APPROVED->ARCHIVED; same status allowed.
Labels are integer-first; averages use non-negative floor division. Alerts count each successful
REGISTER/UPDATE snapshot with score below 250 or complexity at least 90. Rollback restores the
snapshot before the last mutation and is atomic. Errors print `ERR <CODE>` and processing continues.
