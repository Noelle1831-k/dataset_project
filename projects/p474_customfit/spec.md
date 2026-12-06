# CustomFit CLI Specification

All input is line-oriented. Blank lines are ignored. `EOF` or the command `QUIT` exits 0.
All successful and invalid operations print to stdout and exit 0.

## Commands

- `PROFILE <uid> <level> <goal> <minutes>`
  - uid: 1..16 ascii alphanumeric/_/-
  - level: 1..10
  - goal: strength|cardio|mobility|loss
  - minutes: 15..180
  - Creates or updates a profile. Output `OK PROFILE <uid>`.
- `ADD <eid> <name> <category> <intensity> <duration>`
  - category: strength|cardio|mobility
  - intensity: 1..10, duration: 5..120
  - Adds an exercise; duplicate id fails. Output `OK ADD <eid>`.
- `PLAN <uid>`
  - Builds up to five exercises with total duration not exceeding the profile minutes.
  - Score = goal preference weight * 100 + (10 - |intensity-level|) * 6 + max(0, 40-duration).
  - Sort by score descending, then eid ascending; greedily scan, skipping exercises that no longer fit.
  - Output header `PLAN <uid> <count> <total> <rest_days>`, one `ITEM <eid> <duration>` per choice, then `END`.
  - `rest_days = 7 - min(7, (total+29)//30)`.
- `LOG <uid> <eid> <day> <minutes>`
  - day: 1..366, minutes: 1..240; user and exercise must exist.
  - Output `OK LOG <uid> <eid> <day>`.
- `UNDO`
  - Reverts the most recent PROFILE/ADD/LOG mutation. Output `OK UNDO <KIND>`.
  - Empty history is `ERR NO_HISTORY`.
- `LIST <uid> <category>`
  - category: all|strength|cardio|mobility; user must exist.
  - Output `LIST <uid> <count> <total>`, then `ITEM <day> <eid> <minutes>` sorted by day descending,
    eid ascending, minutes ascending, then `END`.
- `STATS <uid>`
  - Output `STATS <uid> <sessions> <total> <avg> <longest_streak> <active_days>`.
  - `avg = total // sessions` (0 when empty); active days use unique logged days.
  - Then `CAT <strength> <cardio> <mobility>` (session counts), `FAV <eid> <total_minutes>`
    (maximum logged minutes, tie by eid ascending; `- 0` when empty), then `END`.

## Errors

`ERR ARG_COUNT`, `ERR INVALID_ID`, `ERR INVALID_NAME`, `ERR INVALID_LEVEL`,
`ERR INVALID_GOAL`, `ERR INVALID_MINUTES`, `ERR INVALID_CATEGORY`,
`ERR INVALID_INTENSITY`, `ERR INVALID_DURATION`, `ERR INVALID_DAY`,
`ERR USER_NOT_FOUND`, `ERR EXERCISE_NOT_FOUND`, `ERR DUP_EXERCISE`,
`ERR UNKNOWN_COMMAND`, `ERR NO_HISTORY`.
