# SecureDetect Model-B specification

The engine reads whitespace-separated `key=value` command lines from stdin and writes one
canonical result line per successful non-empty command. Blank lines are ignored; `EXIT`, `QUIT`
and EOF terminate with status 0. Invalid input writes exactly `ERR <CODE>` and never aborts.

## Commands
- `REGISTER id=<id> category=<word> severity=<1..5> confidence=<0..10000> source=<word> [status=OPEN]`
  adds a canonical threat and replies `OK REGISTER id=... score=... alert=0|1`.
- `UPDATE id=<id> field=<category|severity|confidence|source|status> value=<value>`
  changes one field and replies `OK UPDATE id=... field=... score=...`.
- `REMOVE id=<id>` replies `OK REMOVE id=... revision=...`.
- `INSPECT id=<id>` replies one `RECORD id=... category=... severity=... confidence=... source=... status=... score=... alert=... revision=...`.
- `FILTER [field=...] [value=...] [min_score=<int>] [max_score=<int>] [status=...] [category=...] [severity=<1..5>]`
  replies `COUNT n` then `ROW ...` lines sorted by id. The paired field/value form accepts
  category, status, severity, source, alert. Explicit filters are combined with AND.
- `LEADERBOARD n=<1..100> [status=...] [category=...]` replies `LEADERBOARD k` then
  `RANK r id=... score=...` sorted by score descending then id ascending.
- `REPORT` replies one summary with total/open/mitigated/ignored/alerts/mean/median/p95/max/min.
- `ROLLBACK steps=<0..1000>` restores registry state before the last N mutations. A rollback
  does not add history; revision becomes the restored snapshot revision.

## Fixed semantics
Statuses are OPEN, MITIGATED and IGNORED. Scores are integer:
`score = severity*2000 + confidence//2` (confidence floor-divided by 2). A record alerts when
`score >= 12000`. Identifiers are uppercased, categories uppercased and sources lowercased.
Mean is floor division by record count. Median is the lower median (index `(n-1)//2`). P95 uses
nearest rank `ceil(0.95*n)` implemented with integer arithmetic. Error codes include SYNTAX,
ARG_UNKNOWN, ARG_MISSING, ARG_DUP, RANGE, VALUE, DUPLICATE, NOT_FOUND, ROLLBACK_RANGE and
FILTER_CONFLICT.
