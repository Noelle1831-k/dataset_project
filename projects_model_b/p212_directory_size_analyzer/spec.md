# Directory Size Analyzer — Model-B line protocol

## Purpose

A headless engine that tracks directory entries (path, byte size, file count,
depth, tier, lifecycle status), supports exact rollback of every mutation,
and reports integer size statistics with deterministic tie-breaking.

## Transport

* One command per line on `stdin`; one or more result lines on `stdout`.
* Blank lines and lines starting with `#` are ignored.
* `EXIT`, `QUIT` and end-of-file terminate the loop with exit code `0`.
* Unknown verbs, bad tokens and invalid values print `ERR <CODE>` and never
  terminate the process. Exit code remains `0` for every input.

## Entity

| field   | type | bounds                     |
|---------|------|----------------------------|
| id      | str  | 1..32 chars `[A-Za-z0-9_-]`, unique |
| path    | str  | 1..96 chars, must start `/`, no spaces |
| tier    | str  | 1..16 chars `[a-z0-9_-]`   |
| bytes   | int  | 0 .. 2,000,000,000,000     |
| files   | int  | 0 .. 100,000,000           |
| depth   | int  | 0 .. 64                    |
| status  | str  | `active` or `archived`     |

Invariant: every stored entity satisfies the bounds and valid status/tier.
At most 128 entities may be registered (`ERR LIMIT` beyond that).

## Commands

| verb | arguments | result |
|------|-----------|--------|
| `REGISTER` | required `id path bytes files`, optional `tier`(default `misc`) `depth`(default 0) `status`(default `active`) | `OK REGISTER id=.. count=.. total=..` |
| `UPDATE` | `id` plus at least one of `bytes files depth tier status` | `OK UPDATE id=.. bytes=.. files=.. depth=.. status=.. tier=..` |
| `REMOVE` | `id` | `OK REMOVE id=.. removed=.. count=.. total=..` |
| `ROLLBACK` | optional `steps` (1..32, default 1) | `OK ROLLBACK steps=.. undone=.. count=.. total=.. depth=..` |
| `FILTER` | optional `tier status min_bytes max_bytes depth sort order limit` | header + `ROW` lines |
| `REPORT` | no arguments | header + `TIER` + `TOP` lines |
| `INSPECT` | `id` | one `OK INSPECT` line |

`sort` is one of `bytes files depth path id` (default `bytes`); `order` is
`asc` or `desc` (default `desc`); `limit` is 1..50 (default 5). Sorting is
multi-key: primary key per request, then `id` ascending as the final tie
break. `REPORT`/`INSPECT` rank by `bytes` descending, then `id` ascending.

## Output formats

```
FILTER:
OK FILTER count=<matched> total=<matched bytes> shown=<rows>
ROW rank=<1..n in matched set> id=<id> path=<path> tier=<tier> bytes=<n> files=<n> depth=<n> status=<status>

REPORT:
OK REPORT count=<n> total=<n> mean=<n> median=<n> p90=<n> max=<n> min=<n> outliers=<n> tiers=<n>
TIER bytes=<n> count=<n> name=<tier>          (bytes desc, name asc)
TOP rank=<k> id=<id> bytes=<n>                (bytes desc, id asc, k <= 3)

INSPECT:
OK INSPECT id=<id> path=<p> tier=<t> bytes=<b> files=<f> depth=<d> status=<s> rank=<r> of=<n> share_bp=<bp>
```

* `mean = total // count`
* `median`: middle value, or floor average of the two middle values
* `p90`: sorted (bytes,id), index `(count-1)*90 // 100`
* `outliers`: count of entities with `bytes > 2 * mean` (strict)
* `share_bp = bytes * 10000 // total`, `0` when total is `0`
* All values are non-negative integers; no floating point is ever printed.

## Error codes

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR RANGE`, `ERR NOT_FOUND`, `ERR EXISTS`,
`ERR EMPTY`, `ERR LIMIT`, `ERR ARG_REQUIRED`, `ERR DUP_KEY`.
Each error is terminal for that line only; following valid lines still run.

## Journal / rollback semantics

Every successful `REGISTER`, `UPDATE` and `REMOVE` pushes the pre-mutation
snapshot onto the journal. `ROLLBACK steps=k` restores the snapshot recorded
`k` mutations ago and truncates the journal to that depth. Rollback itself is
not journalled. `ROLLBACK` with no history yields `ERR EMPTY`; asking for more
steps than journalled yields `ERR RANGE`.
