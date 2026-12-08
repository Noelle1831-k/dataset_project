# TaskArranger (Model B) -- line protocol

Input is UTF-8 stdin, one command per non-blank line. Output is stdout.
Tokens are whitespace separated. `key=value`; keys are unique per line.
Integers are base-10, optionally negative for rejection testing. All state is in-memory.
EOF/EXIT/QUIT terminate with status 0; malformed commands print `ERR CODE` and continue.

## Commands
- `REGISTER id=INT title=TOKEN cat=WORK|PERSONAL|HEALTH|STUDY priority=0..100 duration=1..480 deadline=0..1440`
- `UPDATE id=INT key=title|cat|priority|duration|deadline|status value=VALUE`
- `REMOVE id=INT`
- `SCHEDULE capacity=1..10080 [category=CAT]` -- pending tasks sorted priority desc, deadline asc, duration asc, id asc; greedily place fitting tasks; selected become PLANNED.
- `FILTER [category=CAT] [status=PENDING|PLANNED] [minprio=0..100]` -- sorted priority desc, deadline asc, id asc.
- `REPORT`
- `ROLLBACK steps=1..64`
- `EXIT` / `QUIT`

## Determinism and errors
No clock, randomness, files, or floating point. Median is the lower median; p90 uses nearest-rank.
Errors: `ERR SYNTAX`, `ERR BAD_ARG`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR NO_HISTORY`, `ERR UNKNOWN_CMD`.
Every error exits 0 and leaves state unchanged. Success lines are documented in README.md.
