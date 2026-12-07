# Test Suite Manager (Model-B cohort)

A stdin -> stdout line protocol engine that tracks test cases grouped by suite.
Every line is one command. Blank lines are ignored. `EXIT`, `QUIT` or EOF ends
the session with exit code 0. All numbers are integers; no floating point.

## Domain model

A test case has: `id` (ASCII name, 1..16 chars, letters/digits/`_`/`-`),
`suite` (same name rule), `priority` 1..5 (1 = most important),
`status` in `PENDING|PASS|FAIL|SKIP|BLOCK`, `duration_ms` 0..60000, `attempts`.

Case score in basis points:
`weight(priority) * factor(status) / 100` (integer floor division),
where weight = 10000, 8000, 6000, 4000, 2000 for priority 1..5 and
factor = PENDING 0, PASS 100, FAIL 0, SKIP 50, BLOCK 25.

## Commands

| command | form | success output |
|---|---|---|
| CREATE | `CREATE <id> <suite> <priority> <duration_ms>` | `OK CREATE <id> <suite> p=<prio> dur=<dur>` |
| UPDATE | `UPDATE <id> <status> <duration_ms>` | `OK UPDATE <id> <status> dur=<dur> attempts=<n>` |
| REMOVE | `REMOVE <id>` | `OK REMOVE <id> total=<cases>` |
| ROLLBACK | `ROLLBACK <n>` | `OK ROLLBACK <n> total=<cases>` |
| RUN | `RUN <suite>` | RUN/SUMMARY lines (see below) |
| FILTER | `FILTER key=value ...` | CASE lines + `COUNT <n>` |
| REPORT | `REPORT` | REPORT line + up to 5 `SUITE` lines |

CREATE rejects duplicate ids (`ERR DUP`); UPDATE requires an existing id
(`ERR NOTFOUND`); both mutate history. REMOVE of an unknown id is
`ERR NOTFOUND`. No case mutation is journaled when validation fails.

ROLLBACK `<n>` restores the registry to the state before the last `n`
mutations, `1 <= n <= 64` and `n <= journal length`; otherwise `ERR RANGE`
(empty journal -> `ERR EMPTY`). Rollback itself is not journaled.

RUN orders the suite by `priority asc, duration asc, id asc`, packs the cases
into sequential time slots starting at 0, and prints one line per case:

`RUN <seq> <id> p=<prio> start=<s> end=<e> status=<status> score=<bps>`

then `SUMMARY suite=<s> taken=<n> pass=<> fail=<> skip=<> block=<> pending=<> score=<bps>`
where the suite score is `sum(case scores) // max(1, n)`. An empty suite is
`ERR EMPTY`.

FILTER accepts the keys `suite`, `status`, `priority`, `min_duration`,
`max_duration` (all optional, no duplicates, unknown key -> `ERR ARG`).
Results are sorted by id and printed as
`CASE <id> <suite> p=<prio> <status> <dur> <score>`, followed by `COUNT <n>`.

REPORT prints global counters, mean/median/nearest-rank p95 of durations,
and the per-suite ranking (score desc, case count desc, name asc):

`REPORT cases=<n> suites=<k> pass=<> fail=<> skip=<> block=<> pending=<> mean=<ms> median=<ms> p95=<ms> score=<bps>`
`SUITE <name> cases=<n> score=<bps>`

## Errors

`ERR SYNTAX` (token/argument count), `ERR ARG` (bad name, status or filter key),
`ERR RANGE` (number outside bounds), `ERR DUP`, `ERR NOTFOUND`, `ERR EMPTY`,
`ERR UNKNOWN <command>`. Every error keeps the process alive and exits 0.
