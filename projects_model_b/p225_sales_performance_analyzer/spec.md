# Sales Performance Analyzer — line protocol specification

Deterministic `stdin -> stdout` engine. One command per line; blank lines ignored;
`EXIT`, `QUIT` or EOF terminate with exit code `0`. Every failure prints a single
`ERR <CODE>` line and the process keeps running.

## Commands

### REGISTER
`REGISTER id=<ID> rep=<NAME> region=<R> amount=<CENTS> units=<N>`

| field  | rule |
|--------|------|
| id     | alnum/`-`/`_`, 1..16 chars, unique |
| rep    | alnum/`-`/`_`, 1..16 chars |
| region | NORTH \| SOUTH \| EAST \| WEST (case-insensitive) |
| amount | `0..9999999` integer cents |
| units  | `1..9999` |

Reply `OK REGISTER <id>`. Errors: `ERR SYNTAX`, `ERR BAD_ARG`, `ERR DUP_ID`,
`ERR LIMIT` (registry holds at most 128 deals).

### CLOSE
`CLOSE id=<ID>` — OPEN deal becomes CLOSED and starts contributing revenue.
Reply `OK CLOSE <id>`. Errors: `ERR NOT_FOUND`, `ERR BAD_STATE`.

### REFUND
`REFUND id=<ID>` — CLOSED deal becomes REFUNDED and drops out of revenue.
Reply `OK REFUND <id>`. Errors: `ERR NOT_FOUND`, `ERR BAD_STATE`.

### INSPECT
`INSPECT id=<ID>` — Reply
`DEAL id=<id> rep=<rep> region=<R> amount=<a> units=<u> status=<S>`.
Errors: `ERR NOT_FOUND`.

### FILTER
`FILTER [region=R] [status=S] [min=A] [max=A] [sort=amount|units|id|rep] [desc=0|1] [limit=N]`

Sort ascending by the chosen key with `id` ascending as the final tie-break;
`desc=1` inverts only the primary key. `limit` is `1..50`, default `50`.
Reply `COUNT <n>` followed by one `DEAL ...` line per match (best first).

### LEADERBOARD
`LEADERBOARD k=<N>` (`1..20`) — ranks reps holding at least one CLOSED deal by
revenue desc, then closed-deal count desc, then rep name asc.
Reply `LEADERBOARD <n>` then `RANK <i> rep=<rep> revenue=<r> deals=<c>`.

### REPORT
`REPORT` (no arguments) — aggregates over CLOSED deals only.

```
REPORT deals=<total> open=<o> closed=<c> refunded=<r>
REVENUE cents=<rev> units=<u>
AMOUNT mean=<m> median=<md> p90=<p> max=<mx>
OUTLIERS count=<x> threshold=<t>
```

`mean` = `revenue // closed_count`; `median` = middle element, or
`(a+b) // 2` for even counts; `p90` index = `((n-1)*90) // 100`;
`threshold` = `3 * mean`; an outlier is `amount > threshold`.
Empty input yields zeroes.

### ROLLBACK
`ROLLBACK n=<K>` (`1..50`) — replay the stored snapshot taken before the last
`K` mutations. Reply `OK ROLLBACK undone=<a> seq=<s>`.
Errors: `ERR BAD_ARG`, `ERR EMPTY` (nothing recorded yet).

## Integer-first parity
All money is integer cents. All divisions are floor divisions on non-negative
values, so C, C++, JS and Python agree bit for bit. No clocks, no RNG, no file I/O.
