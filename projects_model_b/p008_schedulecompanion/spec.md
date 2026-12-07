# ScheduleCompanion — Model-B Protocol Spec

Headless, deterministic `stdin -> stdout` line engine. Blank lines are ignored.
`EOF`, `EXIT` and `QUIT` terminate with exit code `0`. Every malformed input
prints one `ERR <CODE> ...` line and keeps the process alive with exit code `0`.

## State model

A task record is `{ tid, pri, dur, due, tag }` with fixed integer domains:

| field | domain | meaning |
|-------|--------|---------|
| tid   | 1..16 alphanumeric chars | unique identifier |
| pri   | 1..5  | priority, 5 is highest |
| dur   | 5..480 | duration in minutes |
| due   | 0..365 | days remaining (0 = today) |
| tag   | 1..12 alphanumeric chars | grouping label |

## Deterministic score (exact integers, no floats)

```
score = pri * 200 + max(0, 50 - due) * 4 + max(0, 60 - dur)
```

Range `200..1260`. Total ordering for every listing:
`score DESC, due ASC, dur ASC, tid ASC`.

## Commands

### `ADD id=<tid> pri=<1..5> dur=<5..480> due=<0..365> tag=<word>`
Registers a task. Output: `OK ADD <tid> score=<score>`.
Errors: `ERR BAD_ARG ...` (syntax/type/range), `ERR DUPLICATE <tid>`.

### `UPDATE id=<tid> pri=<..> dur=<..> due=<..> tag=<..>`
Partial update: every supplied field is validated before any mutation is
applied. At least one field besides `id` is required.
Output: `OK UPDATE <tid> score=<score>`.
Errors: `ERR BAD_ARG <detail>`, `ERR NOT_FOUND <tid>`.

### `REMOVE id=<tid>`
Deletes a task. Output: `OK REMOVE <tid> remaining=<n>`.
Errors: `ERR NOT_FOUND <tid>`.

### `PLAN budget=<5..2400>`
Greedy allocation in total order. A task is placed when its duration fits the
remaining budget; otherwise it is skipped and allocation continues (no
fragmentation abort). Start times accumulate from 0.
Output:
```
PLAN budget=<b> used=<u> skipped=<s> util=<bps>
SLOT <tid> start=<s> end=<e> pri=<p>
END used=<u>
```
`util` is floor(`used * 10000 / budget`) basis points; budget is non-negative
so no signed-division ambiguity exists. Empty registry yields a header with
`used=0 skipped=0 util=0` plus `END used=0`.

### `FILTER [pri_min=<1..5>] [due_max=<0..365>] [tag=<word>]`
All predicates are optional and combine with AND. Unknown keys are rejected.
Output: `FILTER count=<n>` then one `TASK ...` line per match in total order,
then `END count=<n>`.

### `REPORT`
Aggregate report over all tasks:
```
REPORT count=<n> total=<sum dur> mean=<floor mean> median=<n> p90=<n> overdue=<due==0> bands=<p5>/<p4>/<p3>/<p2>/<p1>
TOP <tid> score=<s>        (up to 3, total order)
END count=<n>
```
`median` of even counts is the floor of the mean of the two middle durations;
`p90` is nearest-rank at index `ceil(0.9 * n) - 1` computed as
`(9 * n + 9) // 10 - 1`, clamped to `n - 1`.

### `ROLLBACK steps=<1..32>`
Restores the registry to the snapshot `steps` mutations ago and truncates the
newer journal history to that point. Every successful ADD/UPDATE/REMOVE pushes
one journal snapshot, so repeated rollbacks walk the same chain backwards.
Output: `OK ROLLBACK <steps> rev=<revision>`.
Errors: `ERR BAD_ARG ...`, `ERR ROLLBACK_RANGE steps=<n> avail=<a>`.

### `EXIT` / `QUIT`
Terminates. No output is required.

## Error taxonomy

`ERR BAD_ARG <detail>` — syntax, unknown key, duplicate key, bad integer, range.
`ERR DUPLICATE <tid>` — ADD with an existing id.
`ERR NOT_FOUND <tid>` — UPDATE/REMOVE of an unknown id.
`ERR ROLLBACK_RANGE steps=<n> avail=<a>` — insufficient history.
