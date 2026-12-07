# System Backup Manager — Model-B CLI Contract

Line protocol on stdin/stdout. One command per line, whitespace separated,
first token is the verb (case-insensitive), the rest are `key=value` pairs.
Blank lines are ignored. `EXIT`, `QUIT` or EOF terminate with code 0.
Every invalid input prints exactly one `ERR <CODE>` line and keeps running.

## Archive entity
`id` (1..24 chars: letters, digits, `_`, `-`), `target` (1..32 chars:
letters, digits, `.`, `_`, `-`, `/`), `mode` in {`FULL`,`INCR`}, `size` MB in
0..1000000, `ratio` compression ratio in basis points 0..10000.
Default ratio: FULL=9000, INCR=3000. Effective MB = `size * ratio // 10000`.

## Commands
1. `REGISTER id=<id> target=<t> mode=<FULL|INCR> size=<n> [ratio=<bp>]`
   -> `OK REGISTER <id> <size> <ratio>`
2. `UPDATE id=<id> [target=] [mode=] [size=] [ratio=]` (>=1 field;
   changing mode without ratio resets ratio to that mode's default)
   -> `OK UPDATE <id> <size> <ratio>`
3. `REMOVE id=<id>` -> `OK REMOVE <id> <size>`
4. `RESTORE id=<id> [budget=<n>]` -> `OK RESTORE <id> <status> <cost> <remaining>`
   cost = `(effective * 3) // 2 + 7`; status FULL when budget >= cost (or no budget),
   PARTIAL when 0 < budget < cost, BLOCKED when budget == 0 and cost > 0.
   remaining = max(cost - budget, 0). Read-only: journal untouched.
5. `FILTER [mode=<ALL|FULL|INCR>] [min=<n>] [max=<n>] [target=<sub>] [sort=<id|size|ratio>]
   [dir=<asc|desc>] [topk=<n>]`
   -> `FILTER <count>` then one `ROW <id> <target> <mode> <size> <ratio>` per row.
   Inclusive min/max, case-sensitive substring on target. Sort default id/asc.
   Final tie-break is always id ascending. topk=0 prints `FILTER 0`.
6. `ROLLBACK steps=<n>` (1..1000, n <= journal depth) -> restores the state
   before the oldest of the n mutations, pops them, then
   `OK ROLLBACK <n> <journal_depth>`.
7. `REPORT` (no args) ->
   `REPORT <count> <total> <units> <mean> <median> <p90> <max> <min> <outliers> <full> <incr>`
   mean = total // count (0 when empty); median = middle or `(a+b)//2`;
   p90 index = `(9*count + 9)//10 - 1`; outliers = count(size > 2*median) when
   median > 0 else 0.

Only REGISTER, UPDATE, REMOVE mutate and push a journal snapshot.

## Error codes
`SYNTAX` (bad pair / empty value), `UNKNOWN_CMD`, `DUP_ARG`, `MISSING_ARG`,
`UNKNOWN_ARG`, `BAD_INT`, `BAD_ID`, `BAD_TARGET`, `BAD_MODE`, `BAD_ARG`,
`BAD_SORT`, `RANGE`, `DUP_ID`, `NOT_FOUND`, `NO_FIELDS`, `NO_HISTORY`.
All output is space separated ASCII; exit code is always 0 unless the
process cannot start.
