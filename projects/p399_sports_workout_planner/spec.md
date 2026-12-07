# Sports Workout Planner

Pure stdin/stdout line protocol. Blank lines are ignored; `QUIT` or EOF exits 0.
All integers are non-negative after validation. Invalid input prints one `ERR CODE`
line and processing continues.

## Commands

- `INIT <sport> <goal> <target_minutes>`: once per process. Sport is one of RUN,
  CYCLE, STRENGTH, SWIM, HIIT. Goal is CUT, BULK, ENDURANCE, RECOVERY. Target is
  1..10000.
- `ADD <id> <type> <sets> <reps> <load> <duration>`: type is STRENGTH, CARDIO or
  MOBILITY; id is 1..16 chars from A-Z, 0-9, `_`, `-`; sets 1..20; reps 0..500;
  load 0..500; duration 1..600.
- `UPDATE <id> <sets> <reps> <load> <duration>`: changes numeric fields only.
- `REMOVE <id>`: deletes an exercise.
- `LOG <id> <actual_reps> <rpe>`: records one completed session, 0..5000 reps
  and RPE 1..10.
- `UNDO`: restores the exact state before the last ADD/UPDATE/REMOVE/LOG.
- `QUERY LIST [type]`: sorted by id; optional type filter.
- `QUERY TOP <k>`: score ranking, k 1..1000.
- `QUERY STATS`: aggregate report.
- `QUERY TIPS`: three deterministic coaching tips.

## Score and ordering

Base score, then add `sessions * 100`:

- STRENGTH: `sets * reps * (load + 10) + duration * 15`
- CARDIO: `reps * (duration + load + 5) + sets * 20`
- MOBILITY: `sets * (duration + reps + 20) + load * 2`

Ranking is score descending, then duration descending, then id ascending.

## Output

- `OK INIT <sport> <goal> target=<n>`
- `OK ADD <id>`, `OK UPDATE <id>`, `OK REMOVE <id>`
- `OK LOG <id> sessions=<n> reps=<sum> score=<score>`
- `OK UNDO <action> <id>`
- `LIST <count>` followed by `ITEM <id> <type> sets=<n> reps=<n> load=<n> dur=<n> sessions=<n> score=<n>`
- `RANK <count>` followed by `R <position> <id> <score>`
- `STATS total=<n> planned=<n> done=<n> sessions=<n> reps=<n> avg=<n> target=<n> progress=<bp> top=<id-or->`
- `TIP warmup 10min mobility before <sport>`
- `TIP load cap <percent>% weekly increase`
- `TIP recovery <days> days per week`

`progress` is `min(10000, planned_minutes * 10000 // target)` and `avg` is the
floor of summed scores divided by exercise count. Empty aggregates are zero and
the top id is `-`.

## Errors

Codes: `SYNTAX`, `UNKNOWN`, `BAD_ID`, `BAD_ARG`, `BAD_SPORT`, `BAD_GOAL`,
`BAD_TYPE`, `BAD_QUERY`, `DUP_ID`, `NOT_FOUND`, `NO_INIT`, `ALREADY_INIT`,
`NO_UNDO`, `LIMIT`.
