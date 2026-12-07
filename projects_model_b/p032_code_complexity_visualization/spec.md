# Code Complexity Visualization — Model-B CLI specification

A deterministic `stdin`/`stdout` line protocol over a stateful catalogue of code
snippets. Every numeric value is an integer; there is no floating-point math.
Blank lines are ignored. `EOF`, `EXIT`, and `QUIT` terminate with status 0.
Invalid input never crashes: it emits one `ERR <CODE>` line and processing
continues.

## Snippet fields

`id` (1..32 chars, `A-Z a-z 0-9 _ -`), `lang` (`c|cpp|js|py`), `loc`
(1..100000), `cyclo` (1..10000), `depth` (0..1000), `dup`
(0..1000, and `dup <= loc`). Registration order is monotonic and used only
internally.

Risk is an exact integer basis-point score in `0..10000`:

```
dup_rate = (dup * 10000) // loc
risk = 100
     + min(5000, (cyclo - 1) * 320)
     + min(2500, depth * 360)
     + min(1500, (dup_rate * 1500) // 10000)
     + min(1000, (loc // 10) * 40)
risk = min(10000, risk)
```

Grades: `LOW` below 3000, `MEDIUM` 3000..5499, `HIGH` 5500..7499,
`CRITICAL` from 7500.

## Commands

* `REGISTER id=.. lang=.. loc=.. cyclo=.. depth=.. dup=..` — create a snippet.
* `UPDATE id=.. [loc=..] [cyclo=..] [depth=..] [dup=..]` — at least one mutable
  metric; `id`/`lang` are immutable.
* `REMOVE id=..` — delete a snippet while journaling its snapshot.
* `ROLLBACK [steps=N]` — default 1; undo up to N successful mutations.
* `FILTER [lang=..] [grade=..] [risk_min=..] [risk_max=..] [cyclo_min=..]
  [cyclo_max=..] [depth_min=..] [depth_max=..] [dup_min=..] [dup_max=..]
  [sort=id|risk|grade|loc|cyclo|depth|dup] [order=asc|desc] [limit=N]`.
* `LEADERBOARD [metric=risk|loc|cyclo|depth|dup] [top=N] [order=asc|desc]`.
* `REPORT` — counts, totals, integer mean/median/p90, grade histogram, hotspot.

`FILTER` prints `FILTER count=N` and then one `SNIPPET ...` line per row.
`LEADERBOARD` prints a header and `RANK ...` rows. Ties always resolve by
ascending `id`, independent of primary sort direction. `REPORT` prints two lines
(empty registries use `TOP id=none risk=0 grade=NONE`). Successful mutations print
`OK ...`; errors are `ERR ARG`, `ERR SYNTAX`, `ERR CMD`, `ERR NOT_FOUND`,
`ERR DUP_ID`, or `ERR EMPTY`.
