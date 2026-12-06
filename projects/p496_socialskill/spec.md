# p496_socialskill — SocialSkill

Line protocol on stdin, one command per line, output one or more lines per command.
Blank lines are ignored. `QUIT` or EOF ends the process with exit code 0.
All numbers are integers; no floating point is used anywhere.

## Commands

### USER <uid> <level>
Create a learner. `uid` is 1..16 chars of `[A-Za-z0-9_-]`. `level` is 1..10.
Errors: `ERR ARGS`, `ERR ID`, `ERR LEVEL`, `ERR USER_EXISTS`.
Success: `OK USER <uid> <level>`

### EXERCISE <eid> <skill> <difficulty>
Register an exercise. `skill` is one of `COMM EMPATHY LISTEN CONFLICT`. `difficulty` 1..5.
Errors: `ERR ARGS`, `ERR ID`, `ERR SKILL`, `ERR DIFF`, `ERR EX_EXISTS`.
Success: `OK EXERCISE <eid> <skill> <difficulty>`

### LOG <uid> <eid> <score>
Record a completed attempt. `score` 0..100.
Awarded points (integers, floor division on non-negative values):
`awarded = difficulty * 10 * score / 100`; if `score >= 90` add 5; if `score < 50` halve (floor).
Errors: `ERR ARGS`, `ERR ID`, `ERR UNKNOWN_USER`, `ERR UNKNOWN_EX`, `ERR SCORE`.
Success: `LOG <uid> <eid> <awarded> <user_total>`
Then, when the learner has a goal `g > 0` and `user_total >= g`, one extra line:
`GOAL_MET <uid> <user_total>`

### GOAL <uid> <target>
Set or reset a points goal, `0 <= target <= 100000` (0 clears it).
Errors: `ERR ARGS`, `ERR ID`, `ERR GOAL`, `ERR UNKNOWN_USER`.
Success: `OK GOAL <uid> <target>`

### QUERY STATS | QUERY SKILL <skill> | QUERY USER <uid>
- `STATS`: `STATS users=<u> exercises=<e> logs=<l> points=<p> avg=<a>`
- `SKILL`: `SKILL <skill> attempts=<a> points=<p> avg=<v>`
- `USER`: `USER <uid> level=<l> attempts=<a> points=<p> avg=<v> best=<b> goal=<g> met=<0|1>`
`avg` is floor division, `0` when the count is zero.
Errors: `ERR ARGS`, `ERR SKILL`, `ERR ID`, `ERR UNKNOWN_USER`.

### RANK <skill> <k>
Rank learners that logged attempts in `skill`: points descending, then attempts
ascending, then `uid` ascending. Print the first `k` (1..100).
Line: `RANK <pos> <uid> points=<p> attempts=<a> avg=<v>`
When there is no candidate: `RANK EMPTY`.
Errors: `ERR ARGS`, `ERR SKILL`, `ERR K`.

### UNDO
Roll back the most recent state mutation (`USER`, `EXERCISE`, `LOG`, `GOAL`).
Success: `UNDO <KIND>` where KIND is `USER`, `EXERCISE`, `LOG` or `GOAL`.
Error when nothing is left: `ERR EMPTY`.

## Unknown command
`ERR CMD`
