# p054_test_suite_manager — Line Protocol Specification

Pure stdin -> stdout engine. Every line is one command; blank lines are ignored.
`EOF` or the literal token `QUIT` terminates the process with exit code `0`.
Any invalid input prints exactly one `ERR <CODE>` line on stdout and still exits `0`.
No floating point is used anywhere: all arithmetic is exact integer arithmetic.

## Grammar

`CMD arg1 arg2 ...` — tokens are separated by arbitrary whitespace, command names
are case-insensitive, identifiers are case-sensitive.

Identifier rule: 1..24 characters, each character must be alphanumeric or `_` or `-`.
Unsigned integer rule: decimal digits only, no sign, no leading zero (except `0` itself),
value range is checked per command.
Signed integer rule: optional single leading `+` or `-`, then the unsigned rule.

## State

* `suites`: `suite_id -> budget_ms` (0..1000000). At most 50 suites (`ERR LIMIT`).
* `cases`: `case_id -> {suite, priority, duration}`. At most 300 cases (`ERR LIMIT`).
* `priority` in 1..5, `duration_ms` in 1..100000.
* Derived score of a case: `priority * 20000 + (100000 - duration)` — always non-negative.

## Commands

1. `SUITE <suite_id> <budget_ms>` -> `OK SUITE <suite_id>`
   `ERR DUP` if the suite exists, `ERR ARG` for a malformed id or budget, `ERR LIMIT`.
2. `CASE <case_id> <suite_id> <priority> <duration_ms>` -> `OK CASE <case_id>`
   `ERR NO_SUITE` when the suite is unknown, `ERR DUP` for a duplicate case id.
3. `UPDATE <case_id> <priority> <duration_ms>` -> `OK UPDATE <case_id>`
   `ERR NO_CASE` when unknown; the suite assignment is preserved.
4. `DEL <case_id>` -> `OK DEL <case_id>`; `ERR NO_CASE` when unknown.
5. `UNDO` -> `OK UNDO <SUITE|CASE|UPDATE|DEL>` replays the inverse of the newest
   state change. `ERR EMPTY` when the history stack is empty. Query commands never
   push history. Undoing a `SUITE` creation also removes every case still inside it.
6. `QUERY <suite_id>` -> header `QUERY <suite_id> <count>` followed by one
   `C <case_id> <priority> <duration> <score>` line per case of that suite,
   ordered priority DESC, duration ASC, case_id ASC. `ERR NO_SUITE` when unknown.
7. `SCHEDULE <suite_id> <capacity_ms>` -> header
   `SCHED <suite_id> <picked> <used_ms> <skipped>` then one
   `PICK <case_id> <priority> <duration>` line per selected case.
   Candidates are ordered priority DESC, duration ASC, case_id ASC and greedily
   packed while `used + duration <= capacity`; the rest are counted as skipped.
   `ERR NO_SUITE` when unknown, `ERR RANGE` when capacity > 1000000.
8. `RANK <k>` (1..50) -> header `RANK <count>` with `count = min(k, |cases|)`
   then `R <position> <case_id> <score> <suite>` ordered by score DESC,
   duration ASC, case_id ASC. Positions start at 1. `ERR RANGE` for bad k.
9. `STATS` -> one line
   `STATS cases=<n> suites=<n> total_duration=<x> mean_score=<x> p50_duration=<x> over_budget=<n>`
   where `mean_score = sum(scores) // n` (0 when empty), `p50_duration` is the
   lower median of the sorted durations (0 when empty), and `over_budget` counts
   suites whose current case durations exceed their budget.

## Error codes

`ERR CMD` unknown/empty command, `ERR ARG` arity, identifier or integer syntax,
`ERR RANGE` value outside the documented interval, `ERR DUP`, `ERR NO_SUITE`,
`ERR NO_CASE`, `ERR LIMIT`, `ERR EMPTY`.
