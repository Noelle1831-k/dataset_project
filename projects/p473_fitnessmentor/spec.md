# FitnessMentor — line protocol spec

One command per line on stdin, one or more result lines on stdout. Blank lines are
ignored, `QUIT` or end-of-input exits with code 0. All numbers are integers and the
whole engine is deterministic. Every failure prints `ERR <CODE>` on stdout and still
exits 0.

## Vocabulary

* muscle: `push` `pull` `legs` `core` `cardio`
* equipment: `none` `dumbbell` `band` `machine`
* goal: `strength` `endurance` `weightloss` `mobility`
* id / name: `[A-Za-z0-9_]+`, id <= 24 chars, name <= 31 chars

## Commands

| Command | Syntax | Success output |
| --- | --- | --- |
| ADD | `ADD id name muscle equip minutes intensity` | `OK ADD <id>` |
| DEL | `DEL id` | `OK DEL <id>` |
| USER | `USER id name goal level equip[,equip...]` | `OK USER <id>` |
| AVAIL | `AVAIL member minutes` | `OK AVAIL <id> <minutes>` |
| PLAN | `PLAN member` | `PLAN <id> <count> <total>` then `EX <ex> <muscle> <minutes>` |
| LOG | `LOG member exercise minutes rpe` | `OK LOG <member> <exercise>` |
| UNDO | `UNDO` | `OK UNDO <KIND>` |
| RANK | `RANK member k` | `RANK <id> <n>` then `<pos> <ex> <score>` |
| STATS | `STATS member\|\*` | `STATS ...` detail lines |

Ranges: exercise minutes 5..90, intensity 1..5, member level 1..5, avail 5..240,
log minutes 1..180, rpe 1..10, rank k 1..20. Capacities: 256 exercises, 128 members,
4096 sessions, 256 undo entries, 8 items per plan.

## Suitability score (integer)

```
score = 1000 + (300 - 60 * abs(intensity - level))
      + (minutes <= 30 ? 150 : minutes <= 60 ? 75 : 25)
      + (goal_muscle_match ? 200 : 0)
      + (equipment != none ? 250 : 0)
```

## Plan synthesis

Member budget must be set. Eligible = equipment compatible and `minutes <= remaining`.
Pass 1 walks muscle groups `push,pull,legs,core,cardio` and takes the best scoring
eligible exercise of that group not yet chosen (score desc, id asc). Pass 2 repeatedly
adds the best remaining eligible exercise while one still fits the budget, up to 8
items. No selection means `ERR NO_PLAN`.

## Error codes

`BAD_ARGS` `BAD_ID` `BAD_NAME` `BAD_NUM` `BAD_MUSCLE` `BAD_EQUIP` `BAD_GOAL`
`RANGE` `DUP_ID` `FULL` `NO_EXERCISE` `NO_MEMBER` `NO_BUDGET` `NO_PLAN` `IN_USE`
`NO_UNDO` `UNKNOWN_CMD`

## Analytics

Per member: `SESSIONS`, `MINUTES`, `LOAD` (sum minutes*rpe), `AVG_RPE_CENTI`
(floor of sum(rpe*100)/sessions), `UNIQUE`, `TOP <muscle> <count>` (count desc, then
muscle lexicographic; `TOP NONE 0` when no sessions). `STATS *` reports library-wide
`EXERCISES`, `MEMBERS`, `SESSIONS`, `MINUTES`.
