# FamilyHealthTracker (Model B)

A deterministic stdin/stdout family-health ledger. Commands are single lines of
space-separated `key=value` arguments. Unknown keys, duplicate keys, malformed
numbers and out-of-range values produce `ERR SYNTAX` or `ERR BAD_ARG`; every
error leaves committed state unchanged.

## Commands

- `REGISTER id=<id> name=<token> age=<0..120> role=<adult|child|senior>
  weight=<kg-tenths> height=<cm> [goal=<0..50000>]`
- `UPDATE id=<id> field=<name|role|weight|height|goal> value=<typed-value>`
- `REMOVE id=<id>`
- `LOG id=<id> metric=<weight|height|bp_sys|bp_dia|steps> value=<number> day=<1..365>`
- `SCHEDULE id=<id> kind=<appt|med> day=<1..365> title=<token>`
- `REPORT id=<id>` or `REPORT metric=<score|bmi|steps|weight|logs> top=<1..20>
  [role=<role>] [min_age=<n>] [max_age=<n>]`
- `ROLLBACK steps=<1..64>`
- `EXIT` / `EOF`

`weight` uses deci-kilograms (`70.5` means 70.5 kg) and is kept as the integer
705. Height is whole centimetres. LOG replaces the member's current value for
that metric and increments the log counter.

## Deterministic rules

BMI tenths = `weight10 * 10000 / height_cm^2` using non-negative floor division.
Health score starts at 100:
BMI below 185 tenths loses `(185-bmi)*10//50` (max 20); BMI above 249 loses
`(bmi-249)*10//50` (max 20). Systolic >=140 loses 20, >=130 loses 10;
diastolic >=90 loses 20, >=80 loses 10. A logged step count at or above the
goal adds 10; below half the goal loses 10; no steps loses 5. Score is clamped
to 0..100.

Leaderboard ordering: score/steps/logs descending, weight/BMI ascending,
then member id ascending. Member reports include current vitals where present.

Each successful mutation snapshots the complete ledger before it is applied.
`ROLLBACK steps=n` restores the state before the n most recent mutations and
discards those journal entries. Overlong rollback returns `ERR EMPTY`.

## Output

Successful lines begin with `OK` and include stable `key=value` fields. A
member report begins `REPORT`; a leaderboard row begins `RANK`. Missing vitals
render as `--`. Errors are exactly `ERR <CODE>` and never stop the process.
Exit status is always 0; blank lines are ignored.
