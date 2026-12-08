# Quest Companion CLI Contract (Model-B)

Pure stdin to stdout. Every input line is either blank (ignored), `EXIT`/`QUIT`, or:
`COMMAND key=value key=value ...`. Tokens are whitespace separated and values never contain spaces.
All errors print one line `ERR <CODE>` and processing continues. Exit status is always 0.

## Quest model

A quest has an uppercase-enum category (`COMBAT`, `EXPLORATION`, `PUZZLE`, `SOCIAL`,
`COLLECTION`), difficulty 1..5, objectives 1..20, completed objectives `done`,
status (`ACTIVE`, `PAUSED`, `COMPLETE`), and up to four lowercase tags.

- `progress = (done * 10000) / objectives`, integer floor, range 0..10000.
- `score = difficulty * 1000 + progress`.
- `done == objectives` forces `COMPLETE`. `COMPLETE` is rejected while objectives remain.
- `ACTIVE` and `PAUSED` are rejected once all objectives are done.

Identifiers use ASCII letters, digits, `_`, `-` and are 1..24 characters. Names additionally
permit `.` and are 1..32 characters. Keys are lowercase. Duplicate keys are invalid.
Integer fields accept decimal digits only (leading zeroes allowed) and no sign.

## Commands

- `REGISTER id= name= category= difficulty= objectives= [tags=a,b]`
  Creates a quest (status ACTIVE, done 0) and records checkpoint 1.
  Success: `OK REGISTER id=... ... progress=... score=... history=1`.
- `UPDATE id= [done=N] [status=S]`
  Requires at least one change field. Stores the new state as a checkpoint.
  Success: `OK UPDATE id=... done=... status=... progress=... score=... history=N`.
- `ROLLBACK id= steps=N`
  Removes N latest checkpoints and restores the checkpoint now at the end.
  N must be positive but strictly less than the available history length.
  Success: `OK ROLLBACK id=... steps=N done=... status=... progress=... score=... history=N`.
- `FILTER [category=] [status=] [tag=] [min_progress=] [max_progress=]
  [min_difficulty=] [max_difficulty=] [sort=id|progress|score|difficulty]
  [order=asc|desc] [limit=N]`
  Prints `OK FILTER count=N`, then one `MATCH id=... progress=... status=... category=... score=...`
  line per result. Default sort is id ascending; `limit` defaults to 100 and is 1..100.
  Every explicit bound is inclusive. Ties always break by ascending id.
- `LEADERBOARD metric=progress|score|difficulty [top=N]`
  Prints `OK LEADERBOARD count=N metric=...`, ranked `RANK rank=... id=... value=...`
  lines (top defaults to 5, range 1..20), then one `STATS ...` summary line.
  Ranking is descending by the metric, then descending progress, then ascending id.
- `INSPECT id=Q`
  Prints one `QUEST ...` line including tags and current journal history length.
- `EXIT` or `QUIT` stops; EOF also stops cleanly.

## Stable error codes

`ERR CMD`, `ERR SYNTAX`, `ERR ARG`, `ERR ID`, `ERR TYPE`, `ERR RANGE`, `ERR ENUM`,
`ERR TAG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR HISTORY`, `ERR STATE`.
