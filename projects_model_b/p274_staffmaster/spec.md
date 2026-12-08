# StaffMaster — Model-B Spec

Integer-only stdin/stdout workforce simulator. Commands: `INIT budget=... capacity=...`, `HIRE id=... role=... skill=... salary=...`, `TRAIN id=... points=...`, `ASSIGN id=... task=... load=...`, `REVIEW id=... rating=...`, `ROLLBACK steps=...`, `REPORT mode=summary|employee|filter|leader ...`, `EXIT`.

## State and arithmetic
- Every output line is canonical ASCII; errors are `ERR <CODE>` and never change state.
- `INIT` resets registry, budget, capacity, journal. Bounds: budget 100..999999, capacity 1..500.
- `HIRE` requires INIT, unique id (8..32 lowercase alnum/underscore), role in engineer,sales,support; skill 0..100, salary 10..1000. Hiring cost = salary*2. New satisfaction = 50 + skill//2; load=0; performance computed from skill/load/sat.
- `TRAIN` cost = points*10, points 1..20; skill = min(100, skill+points), satisfaction = min(100, satisfaction+points//2). Requires budget and active employee.
- `ASSIGN` task is lowercase alnum/underscore (1..24), load 0..100. Perf = clamp(skill - load//2 + satisfaction//10, 0, 100). Load > 80 marks status AT_RISK.
- `REVIEW` rating 0..100: satisfaction = (satisfaction + rating)//2; rating < 50 gives status AT_RISK else if perf >= 80 status STAR else ACTIVE.
- `ROLLBACK steps=1..50` restores the state preceding the last N successful mutations; the rollback itself is journaled.
- `REPORT summary` emits aggregate and median/p90 skill, risky count. `employee id=` emits one record. `filter` accepts optional role,min_skill,max_salary,max_load,min_perf; default order skill desc, salary asc, id asc. `leader top=` (1..20) accepts metric=skill|perf|sat, order value desc,id asc, emits RANK lines.
- Money, scores, counts and percentages are integers. Division is floor over non-negative values only.
- Unknown commands/keys, duplicate IDs, missing INIT, budget/capacity failures, and malformed values return `ERR SYNTAX|ARG|STATE|NOT_FOUND|CAPACITY|BUDGET|DUP|RANGE` with exit 0; blank lines ignored; EXIT/EOF exit 0.
