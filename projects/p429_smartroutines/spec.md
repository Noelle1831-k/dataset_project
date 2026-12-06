# SmartRoutines CLI

All input is a line protocol on stdin; blank lines are ignored. Every successful line emits one or more result lines. Invalid lines emit exactly `ERR <CODE>` and processing continues. `QUIT` or EOF exits 0. Integers are decimal and exact.

## Commands

- `EX ADD <id> <name> <category> <minutes> <intensity> <equipment> <calories>`
  Adds a unique exercise. Categories: `strength`, `cardio`, `mobility`. Equipment: `none`, `home`, `gym`. Minutes 1..240, intensity 1..5, calories 0..5000.
  Output: `OK EX ADD <id>`.
- `EX UPD <id> <minutes> <intensity> <calories>` updates metrics. Output `OK EX UPD <id>`.
- `EX DEL <id>` removes the exercise. Output `OK EX DEL <id>`.
- `EX LIST [category]` lists exercises (id ascending): header `EXLIST <count>` then one `EX <id> <name> <category> <minutes> <intensity> <equipment> <calories> <popularity>` per exercise.
- `USER SET <uid> <level> <goal> <max_minutes> <equipment>` creates or replaces a profile. Goals: `strength`, `cardio`, `weight`, `flex`; level 1..5; max minutes 5..600.
  Output: `OK USER SET <uid>`.
- `USER SHOW <uid>` prints `USER <uid> <level> <goal> <max> <equipment> <sessions> <minutes> <calories>`.
- `GEN <uid> <plan_id>` generates a deterministic routine. An exercise is usable when its equipment tier (`none`=0, `home`=1, `gym`=2) does not exceed the user's tier. Score is goal-category affinity plus intensity fit `50 - 10*abs(intensity-level)` plus 20 for exact equipment. Sort score descending, intensity descending, id ascending. Greedily take at most 8 exercises that fit in the remaining minute budget.
  Output: `PLAN <plan_id> <uid> <count> <minutes> <calories>` then `ITEM <exercise_id> <minutes> <intensity>` per item. Empty match => `ERR NO_MATCH`.
- `LOG <uid> <plan_id> <actual_minutes>` completes an existing plan once. Earned calories are `floor(plan_calories * actual_minutes / plan_minutes)`. Adds actual minutes and earned calories to the user, increments each selected exercise's popularity, and records session count.
  Output: `LOG <plan_id> <actual_minutes> <earned_calories>`.
- `TOP <n> [category]` ranks up to n available exercises by popularity desc, intensity desc, id asc. Header `TOP <count>`, then `RANK <position> <id> <popularity> <intensity> <calories>`.
- `STATS` prints global `STATS ex=<n> users=<n> plans=<n> completed=<n> minutes=<n> calories=<n>`.
- `STATS <uid>` prints `STATS uid=<uid> sessions=<n> plans=<n> minutes=<n> calories=<n>` where plans counts generated plans for that user.
- `UNDO` reverses the most recent successful mutating command. Output `OK UNDO <kind> <id>` where kind is one of `EXADD`, `EXUPD`, `EXDEL`, `PROFILE`, `GEN`, `LOG`. Empty history => `ERR EMPTY_HISTORY`.

## Error codes

`SYNTAX`, `BAD_ID`, `BAD_CATEGORY`, `BAD_EQUIPMENT`, `BAD_RANGE`, `EXISTS`, `NOT_FOUND`, `USER_NOT_FOUND`, `PLAN_NOT_FOUND`, `PLAN_USER`, `PLAN_DONE`, `DUP_PLAN`, `NO_MATCH`, `EMPTY_HISTORY`, `HISTORY_FULL`.
