# SimuChem Model-B protocol

A headless deterministic reaction bench. Input is one command per line on stdin;
blank lines are ignored. Output is one or more canonical lines on stdout. Every
failure prints `ERR <CODE>` and processing continues with exit status 0. `EXIT`,
`QUIT`, or end-of-file terminates cleanly.

## Commands

- `DEFINE id=<id> atoms=<1..500> temp=<0..1000> pressure=<1..1000> catalyst=<0..100>`
  Creates an experiment. IDs are unique, 1-24 ASCII alphanumeric/underscore chars,
  and must start alphanumeric. Duplicate IDs yield `ERR DUPLICATE`.
- `RUN id=<id> [cycles=<1..20>]` Simulates an experiment (default one cycle),
  accumulating cycles and replacing its last yield/energy with an integer result.
- `UPDATE id=<id> field=<atoms|temp|pressure|catalyst> value=<int>`
  Changes one condition, validates it, and resets the experiment to READY.
- `REMOVE id=<id>` Deletes an experiment.
- `ROLLBACK steps=<1..100>` Restores the state before the last N successful
  mutations. Insufficient history yields `ERR STATE` with no change.
- `REPORT mode=<summary|top|range|stats> [k=1..100] [min=<0..10000>] [max=<0..10000>]`
  Deterministic aggregate or ranked report. `top` sorts by score descending,
  last yield descending, then id ascending. `range` is score-inclusive and uses
  the same ordering. `stats` reports n/min/max/mean/median/p90/outlier count.
- `EXIT` / `QUIT` end the session.

Unknown command: `ERR COMMAND`; malformed token: `ERR SYNTAX`; missing or extra
argument: `ERR ARG`; numeric domain violation or bad range: `ERR RANGE`; lookup
failure: `ERR NOT_FOUND`.

## Integer model

All arithmetic is signed 64-bit integer arithmetic and every division is floor
division of non-negative values. For conditions a,t,p,c:

`yield = min(10000, (a*19 + c*41 + p*7 + t*3) // 4)`

`barrier = max(1, a*5 + 220 - c*2 - (t // 10))`

`stability = clamp(0, 10000, 10000 - abs(t-350)*7 - abs(p-500)*3)`

`score = (yield*6 + stability*3 + max(0, 10000-barrier*20)) // 10`

`RUN` uses `run_yield = min(10000, yield + cycles*37)` and
`energy = (run_yield*a + p*13) // 100 + cycles*11`. Scores are recomputed from
run_yield/stability/barrier; cycle counts accumulate. Updates reset run state.

## Output

Successful mutations use `OK ...`; reports use `SUMMARY ...`, `TOP ...`, `MATCH ...`,
`RANGE ...`, and `STATS ...`. Key order and spacing are fixed and identical in all
four language implementations.
