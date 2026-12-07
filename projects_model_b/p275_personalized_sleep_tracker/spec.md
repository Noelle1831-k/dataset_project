# Personalized Sleep Tracker (Model B)

Line protocol engine. Blank lines are ignored. Every malformed command prints one `ERR <CODE>` line and the process continues with exit status 0. `EXIT` and `QUIT` stop cleanly.

## Commands
- `REGISTER user=ID bed=HHMM wake=HHMM goal=MINUTES` creates a profile. IDs are 1-16 letters/digits/underscores; HHMM is 0000..2359; goal is 240..720.
- `LOG user=ID date=YYYYMMDD quality=0..100 caffeine=0..10 exercise=0..10` records the latest night and returns its score.
- `UPDATE user=ID bed=HHMM|wake=HHMM|goal=MINUTES` updates exactly one profile field.
- `REMOVE user=ID` deletes the profile and its history.
- `ROLLBACK steps=N` restores the state N successful mutations earlier.
- `QUERY user=ID` inspects one profile; `QUERY scope=all [sort=score|quality|duration|user] [order=asc|desc] [limit=1..50] [min_quality=N] [max_caffeine=N]` filters and ranks.
- `REPORT user=ID` gives an advice summary; `REPORT scope=all` gives mean, median, p90 and outlier counts.

## Deterministic model
Duration is the clockwise minutes from bedtime to wake time. Scores use integer floor arithmetic:
`duration_score = 100 - min(100, abs(duration-goal)//2)`,
`habit = clamp(100 - 6*caffeine + 4*exercise, 0, 100)`,
`score = (40*duration_score + 30*quality + 30*habit)//100`.
Advice precedence: `ADJUST_DURATION`, `REDUCE_CAFFEINE`, `MORE_EXERCISE`, `MAINTAIN`.
Every mutation creates a snapshot. Query ordering is requested key then user ascending; values are never floating point.
