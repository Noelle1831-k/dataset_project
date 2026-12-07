# Code Collaboration Manager (Model-B cohort)

Headless `stdin -> stdout` line protocol for a shared-codebase review ledger.
Every line is `<COMMAND> [key=value ...]`; blank lines are ignored, `EXIT`
(or `QUIT`, or end of input) terminates with exit code `0`. Invalid input
never crashes: it prints `ERR <CODE>` and the session continues.

## Commands

| Command | Arguments | Effect |
|---|---|---|
| `CREATE` | `id= owner= lines= priority=` | Register an OPEN workspace |
| `REVIEW` | `id= lines=` | Add reviewed lines (capped at total lines) |
| `CONFLICT` | `id= delta=` | Adjust the unresolved conflict counter (-10..10) |
| `MERGE` | `id=` | Promote a fully reviewed, conflict-free workspace |
| `REPORT` | `id=` | Emit one `DETAIL` line |
| `FILTER` | `min_score= [status=] [top=]` | Ranked projection, score desc then id asc |
| `ROLLBACK` | `steps=` | Replay journal snapshots backwards |
| `EXIT` | – | Print `BYE`, exit 0 |

## Fields

* `id` / `owner`: 1..16 chars of `[A-Za-z0-9_-]`.
* `lines`: 0..200000. `priority`: 1..5.
* `delta`: -10..10, non-zero.
* `min_score`: 0..100. `top`: 1..200. `steps`: 1..journal length.
* `status`: `OPEN`, `REVIEW`, `MERGE` filter accepts `MERGED` too, or `ALL`.

## Integer scoring (no floating point anywhere)

```
coverage_bp = (reviewed * 10000) // lines          (0 when lines == 0)
score       = clamp(0, 100,
                    (coverage_bp * 70) // 10000
                  + priority * 4
                  + (10 if status == MERGED else 0)
                  - conflicts * 6)
```

## Output shapes

```
OK CREATE id=<id> rev=1 status=OPEN score=<n>
OK REVIEW id=<id> reviewed=<n> coverage_bp=<n> score=<n>
OK CONFLICT id=<id> conflicts=<n> score=<n>
OK MERGE id=<id> rev=<n> status=MERGED score=<n>
OK ROLLBACK steps=<n> remaining=<n>
DETAIL id=<id> owner=<o> lines=<n> reviewed=<n> coverage_bp=<n> conflicts=<n> priority=<p> status=<s> rev=<n> score=<n>
RESULT count=<n>
ROW rank=<i> id=<id> score=<n> lines=<n> status=<s>
BYE
```

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR NOTFOUND`,
`ERR EMPTY` (workspace with no lines), `ERR POLICY` (merge gate),
`ERR STATUS` (illegal transition), `ERR UNKNOWN` (unknown command).
