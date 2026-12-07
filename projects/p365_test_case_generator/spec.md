# p365_test_case_generator — line protocol spec

Engine reads stdin lines, writes stdout lines, exits 0 on EOF or `QUIT`.
Blank lines are ignored. All numbers are integers (no floating point).

## Model
A suite declares a target signature: `name`, `arity` (1..4), domain `lo..hi`
(each in -1000..1000, `lo <= hi`). Cases get a monotonic id `C1, C2, ...`
(ids are never reused after delete, and undo restores the counter).
Case fields: `kind` in {UNIT, EDGE, ERR, PERF}, `weight` 1..10000,
`args` (arity integers in -1000..1000), and a deterministic `expected`
value computed by the expectation oracle (integer only, value < 10007).

Limits: 8 suites, 24 cases per suite, 32 undo snapshots.

## Commands
- `SUITE <name> <arity> <lo> <hi>` -> `OK SUITE <name> <arity> <lo> <hi>`
- `ADD <suite> <kind> <weight> <arg...>` -> `OK ADD <cid>`
- `UPD <suite> <cid> <kind> <weight> <arg...>` -> `OK UPD <cid>`
- `DEL <suite> <cid>` -> `OK DEL <cid>`
- `GEN <suite> <kind> <count>` -> `OK GEN <count>` (1 undo step, count 1..12)
- `QUERY <suite> LIST [kind]` -> `CASE ...` lines + `END LIST <n>`
- `QUERY <suite> FIND <kind> <minwt>` -> lines + `END FIND <n>`
- `QUERY <suite> TOP <k>` -> `RANK <r> <cid> <kind> <weight>` + `END TOP <n>`
- `QUERY <suite> STATS` -> `STATS <name> <n> <sumwt> <mean> <median> <unit> <edge> <err> <perf> <covbp>`
- `QUERY <suite> EXPORT CSV|JSON` -> `BEGIN ...`, rows, `END ... <n>`
- `UNDO` -> `OK UNDO <remaining-depth>` (restores the pre-mutation snapshot)
- `QUIT` / EOF -> exit 0

Case line: `CASE <cid> <kind> <weight> <args space joined> => <expected>`.
CSV row: `C1,UNIT,1000,3 5,42`. JSON row: one object per line with
`id,kind,weight,args,expected` keys.

## Ordering / aggregates
Ordering: weight descending, then numeric id ascending. `STATS` mean is
`sum//count`; median is the middle weight (even count: integer mean of the
two middles); `covbp` = distinct kinds present * 2500. All arithmetic is
non-negative integer arithmetic.

## Errors (exit code stays 0)
`ERR ARG`, `ERR SYNTAX`, `ERR SUITE`, `ERR DUP`, `ERR ID`, `ERR CAP`,
`ERR KIND`, `ERR WEIGHT`, `ERR STATE`, `ERR MODE`. Mutations are atomic:
a failed command never modifies state nor pushes undo history.
