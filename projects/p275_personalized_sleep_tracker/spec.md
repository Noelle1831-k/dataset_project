# Personalized Sleep Tracker — line protocol spec

stdin -> stdout, one command per line. Blank lines ignored. `EOF` / `QUIT` terminate with exit 0.
All arithmetic is integer (durations in minutes, scores 0..100, no floating point).

## Commands

`USER <uid> <name> <target_min> <chrono>`
  uid `[A-Za-z0-9_]{1,16}`, name `[A-Za-z0-9_.-]{1,24}`, target 240..600,
  chrono in `early|neutral|night`. -> `OK USER <uid>`; `ERR EXISTS` when uid taken.

`LOG <uid> <lid> <date> <bed> <wake> <quality> <caffeine> <exercise>`
  lid 1..99999 unique per user, date `YYYY-MM-DD` (1900..2100), bed/wake 0..1439,
  duration = (wake - bed) mod 1440 must be 60..900, quality 1..100,
  caffeine 0..600 mg, exercise 0..240 min. -> `OK LOG <uid> <lid>`

`UPD <uid> <lid> <field> <value>` field in `bed|wake|quality|caffeine|exercise|date`
  -> `OK UPD <uid> <lid>`; `ERR NOENT` unknown lid; values range checked as in LOG.

`DEL <uid> <lid>` -> `OK DEL <uid> <lid>`; `ERR NOENT`.

`UNDO <uid>` reverts the last mutation of that uid (create/delete/update),
  history depth 64 -> `OK UNDO <OP>`; `ERR EMPTY` when nothing to revert.

`LIST <uid> <sortkey> <order> <limit>` sortkey in `date|dur|quality|score`,
  order in `asc|desc`, limit 1..1000. Emits per log:
  `ROW <lid> <date> <dur> <quality> <score>` then `END <count>`.
  Ties are always broken by ascending lid.

`STATS <uid>` -> `STAT <uid> <n> <avgdur> <avgq> <avgscore> <bedsd> <streak> <bestlid> <bestscore>`
  averages are floor(sum/n); bedsd is the integer sqrt of the mean squared bed-time
  deviation; streak is the longest run of consecutive calendar dates whose log has
  quality >= 60; best is the highest score (lowest lid on tie); empty -> `-1 0`.

`RANK <k>` k 1..50. Users with >= 1 log ranked by avg score desc, then streak desc,
  then uid asc: `RANK <pos> <uid> <avgscore> <n>` then `END <count>`.

`REC <uid>` zero or more `REC <uid> <CODE> <value>` lines then `END <count>`,
  codes emitted in fixed order: DURATION, BEDTIME, CAFFEINE, EXERCISE, QUALITY,
  otherwise OPTIMAL; no logs -> `REC <uid> NODATA 0`.

## Per-log score (0..100)

  dev = |dur - target|;  dur_s = clamp(100 - dev*100/240)
  ideal bed by chronotype: early 1290, neutral 1350, night 1410
  d = circular |bed - ideal| (<= 720);  tim_s = clamp(100 - d*100/180)
  base = (dur_s*4 + tim_s*2 + quality*4) / 10
  bonus = min(exercise/16, 10);  pen = min(caffeine/20, 15)
  score = clamp(base + bonus - pen, 0, 100)

## Errors (stdout, exit code 0)

`ERR SYNTAX` wrong arity / non-integer token, `ERR ARGS` malformed uid/name/date/chrono/field/sort,
`ERR DOMAIN` numeric value out of range, `ERR EXISTS`, `ERR NOENT`, `ERR EMPTY`, `ERR UNKNOWN`.
