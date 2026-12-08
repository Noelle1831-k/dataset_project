# TimePlanPlus CLI
One command per stdin line. Blank lines ignored. `EXIT`, `QUIT`, or EOF stop with code 0.
Tokens are `key=value`, separated by spaces. Commands are case-sensitive uppercase.

## TASK mode=add|update|remove id=<id>
add requires title, priority (1..5), estimate (1..480), deadline (1..365). update accepts any of title/priority/estimate/deadline. ids: [A-Za-z0-9_-], length 1..16; titles: [A-Za-z0-9_.-], length 1..24.
Outputs: `OK TASK ADD <id>`, `OK TASK UPDATE <id>`, `OK TASK REMOVE <id>`.
## SLOT id=<id> start=<0..1439> minutes=<1..240>
Reserves a non-overlapping global interval; at most 32 slots. Output `OK SLOT <id> start=<s> end=<e>` or `ERR CONFLICT <id>`.
## PROGRESS id=<id> minutes=<1..480>
Adds completed minutes; DONE once done >= estimate. A DONE task rejects further progress with `ERR STATE`.
Output `OK PROGRESS <id> done=<d> status=<OPEN|DONE>`.
## HABIT id=<id> target=<1..30> action=check|skip
check increments checks and streak, updating best; skip resets streak. Output `OK HABIT <id> checks=<n> streak=<n> best=<n>`.
## QUERY state=all|open|done sort=deadline|priority|ratio|id limit=<0..100>
`0` means unlimited. Emits `RESULT count=<matched>` then up to limit `ROW <id> <title> p=<p> due=<d> done=<done> est=<est> bp=<ratio> state=<STATE>`. Ratio is capped at 10000. Sort keys: deadline asc/due,priority,id; priority asc/priority,deadline,id; ratio desc/ratio,id; id asc/id.
## REPORT
`REPORT tasks=<n> open=<n> done=<n> progress_bp=<bp> priority_mean_x100=<v> priority_median=<v> habits=<n> checks=<n> best_streak=<n> slots=<n> slot_minutes=<n>`
Progress uses capped done over estimates. Median is the lower median.
## ROLLBACK steps=<1..50>
Restores the state before that many successful mutations. `OK ROLLBACK <steps> history=<n>`; insufficient history is `ERR EMPTY`.
Any syntax, key, or value problem prints one `ERR` line and never aborts the process.
