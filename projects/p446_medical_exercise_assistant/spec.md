# Medical Exercise Assistant

A headless, deterministic rehabilitation exercise assistant. The engine reads one
command per line from standard input and writes one result per line to standard
output. Blank lines are ignored. `QUIT` or EOF terminates with exit code 0. All
invalid input yields a single `ERR <CODE>` line and processing continues.

## Data model

An exercise has an integer id, a single-token name, a condition, difficulty
(1..5), target repetitions (1..500), and target minutes (1..120). Conditions are
`CARDIAC`, `ORTHO`, `NEURO`, `PULMONARY`, or `METABOLIC`. A prescription links a
patient token to an exercise with a weekly target (1..21). Session totals are
aggregated per prescription: number of sessions, total repetitions, and total
minutes.

## Commands

- `ADD <id> <name> <condition> <difficulty> <target_reps> <target_minutes>`
  adds a library exercise. Reply `OK ADD <id>`. Duplicate id: `ERR EXISTS`.
- `UPDATE <id> <difficulty> <target_reps> <target_minutes>` updates exercise
  targets. Reply `OK UPDATE <id>`. Missing id: `ERR NOT_FOUND`.
- `DELETE <id>` removes the exercise and all of its prescriptions. Reply
  `OK DELETE <id> <removed_prescriptions>`.
- `PRESCRIBE <patient> <exercise_id> <weekly_target>` assigns an exercise.
  Reply `OK PRESCRIBE <patient> <exercise_id>`. A patient is created implicitly.
  Duplicate link: `ERR DUPLICATE`; unknown exercise: `ERR NOT_FOUND`.
- `LOG <patient> <exercise_id> <reps> <minutes>` records one completed session.
  Reply `OK LOG <patient> <exercise_id>`. Missing prescription: `ERR NOT_FOUND`.
- `LIST [condition]` prints matching exercises ordered by name, then id:
  `EX <id> <name> <condition> <difficulty> <reps> <minutes>`. No matches prints
  nothing; an unsupported condition is `ERR INVALID`.
- `RANK <patient>` computes, for every prescribed exercise, integer metrics:
  completion = min(100, sessions*100/weekly_target), form =
  min(100, total_reps*100/(sessions*target_reps)), duration =
  min(100, total_minutes*100/(sessions*target_minutes)), and score =
  (completion*50 + form*30 + duration*20)/100 (floor division). It prints
  `RANK <position> <exercise_id> <name> <score> <completion> <form> <duration>`
  ordered by score descending, completion descending, form descending, then
  exercise id ascending. Unknown patient: `ERR NO_PATIENT`; known patient with no
  prescriptions: `ERR NO_PRESCRIPTIONS`.
- `STATS` prints one global line:
  `STATS ex=<n> patients=<n> prescriptions=<n> sessions=<n> avg=<n>` where avg is
  the floor mean score over all prescriptions.
- `UNDO` reverts the most recent successful mutating command (ADD, UPDATE, DELETE,
  PRESCRIBE, or LOG). Reply `OK UNDO <action>`. Empty history: `ERR NO_HISTORY`.
- `QUIT` terminates; blank lines are ignored.

Integer parsing is strict: no signs other than a leading `-`, no decimal points,
no trailing characters, and values must lie within the documented ranges.
Unknown commands, wrong argument counts, malformed integers, or invalid tokens
produce `ERR INVALID`. Every response is on stdout and the process always exits 0.
