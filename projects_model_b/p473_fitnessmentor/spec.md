# FitnessMentor Model-B Specification

## Interface
The engine reads one command per line from standard input and writes canonical
lines to standard output. Blank lines are ignored. `EXIT` and `QUIT` stop the
engine with exit code 0. Every malformed command produces one `ERR <CODE>` line
and processing continues.

## State
Profiles hold a goal (`strength`, `endurance`, `mobility`), level `1..5`,
equipment (`none`, `bands`, `dumbbells`, `barbell`, `bench`), and a workout
budget in minutes (`10..180`). Each profile also accumulates sessions, points,
minutes, repetitions, effort counts, and points by muscle group. Exercises hold
an ASCII identifier, name, muscle (`upper`, `lower`, `core`, `full`, `cardio`),
equipment, level, minutes, and intensity. All numeric values are integers.

## Commands
- `REGISTER user=<id> goal=<goal> level=<1..5> equipment=<equipment> minutes=<10..180>`
  creates or updates a profile while preserving its training totals.
- `ADDEX ex=<id> name=<name> muscle=<muscle> equipment=<equipment> level=<1..5> minutes=<5..60> intensity=<1..5>`
  appends one exercise; duplicate identifiers are rejected.
- `PLAN user=<id>` ranks compatible exercises by goal and readiness, then fills
  the user budget with at most six exercises and at most two per muscle group.
  The ranking tie-break is score descending, intensity descending, minutes
  ascending, then exercise identifier ascending.
- `LOG user=<id> ex=<id> reps=<1..100> effort=<1..5>` awards floor points
  `(intensity * 10 + reps) * effort / 5`, updates totals, and emits threshold
  alerts at 40 session points and at 500 lifetime points.
- `REPORT user=<id>` prints integer rollups, lower-median effort, and the leading
  muscle group (alphabetical tie-break).
- `LEADERBOARD metric=<points|minutes|sessions> limit=<1..20>` ranks profiles by
  the selected total descending, then user identifier ascending.
- `ROLLBACK steps=<1..100>` reverses the latest successful state mutations,
  including profile registration/update, exercise addition, and logging.

## Errors and Determinism
Error codes are `SYNTAX`, `COMMAND`, `ARGS`, `DUPLICATE`, `NOT_FOUND`, and
`NO_MATCH`. No floating-point arithmetic, clocks, random input, files, or
network access are used. Unknown or duplicate argument names are syntax errors;
wrong value types, missing/extra fields, and out-of-range values are argument
errors.
