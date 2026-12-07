# FitBuddy Model-B CLI Specification

## Transport
The engine reads UTF-8 command lines from standard input and writes result lines to
standard output. Blank lines are ignored. `EXIT`, `QUIT`, or end-of-file terminate
with status 0. Every malformed operation prints one `ERR <CODE>` line and keeps the
process alive.

## Domain vocabulary
- Goals: `WL` (weight loss), `MG` (muscle gain), `EN` (endurance).
- Fitness levels: integers 1 through 5.
- Equipment is a bit mask: 1 dumbbell, 2 band, 4 machine, 8 barbell, 16 mat.
- Exercise records are static, keyed by `E01` ... `E13`.
- Journal snapshots capture the affected user before each state mutation.

## Commands
- `REGISTER <uid> <goal> <level> <equip>` creates a user.
- `LOG <uid> <exercise> <minutes> <rpe>` appends a workout and returns its load.
- `PLAN <uid>` emits up to four suitable exercises with sets and reps.
- `FILTER <goal> <level> <equip>` lists eligible exercises, strongest match first.
- `REPORT <uid>` emits integer session and load statistics.
- `LEADERBOARD <k>` ranks users by load, sessions, then user id.
- `ROLLBACK <n>` reverses up to `n` recent state mutations.

## Canonical examples
```
REGISTER U1 WL 2 16
OK REGISTER U1
LOG U1 E04 45 6
OK LOG U1 432
REPORT U1
REPORT U1 sessions=1 total=432 mean=432 median=432 max=432 p90=432 top=LEGS
PLAN U1
PLAN U1 4
ITEM E01 2 16
ITEM E11 2 16
ITEM E04 2 16
ITEM E12 2 16
```

## Arithmetic and policy
All arithmetic is integer arithmetic. Exercise load is
`minutes * rpe * (10 + 2 * intensity) // 10`. Loads of at least 600 additionally
emit `ALERT HIGH_LOAD <uid> <load>`. Means, medians, and the 90th percentile use
non-negative integer floor division. Ties always break by canonical ids or names.
No operation reads clocks, random sources, or external files.

## Error codes
`ERR SYNTAX` covers arity and scalar-decoding failures. `ERR DOMAIN` covers values
outside documented ranges. `ERR EXISTS`, `ERR NOT_FOUND`, and `ERR EMPTY` cover
duplicate users, unknown users/exercises, and missing data.
