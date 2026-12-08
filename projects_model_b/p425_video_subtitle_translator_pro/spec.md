# Video Subtitle Translator Pro - line protocol

All input is UTF-8 stdin; output is UTF-8 stdout. One command per non-blank line.
Tokens are whitespace-separated. Arguments are `key=value`. Commands are uppercase.
`EXIT` and `QUIT` stop the engine with exit status 0. Errors print one `ERR <CODE>`
line and keep the process alive with exit status 0. Codes: SYNTAX, ARG, COMMAND,
EXISTS, NOTFOUND, STATE, HISTORY.

## Jobs
A job has id, lang, total segments, source chars, translated segments, quality
basis points, attempts, status and final score. Statuses are PENDING, ACTIVE,
BLOCKED, REVIEW, READY and FINALIZED.

REGISTER id=<1..16 chars> lang=<2 uppercase letters> segments=<1..100000> chars=<0..10000000>
  Creates a unique PENDING job. Reply: `OK REGISTER id=.. lang=.. status=PENDING total=..`
UPDATE id=<id> [progress=<0..total>] [quality=<0..10000>] (at least one)
  Increments attempts and applies the status policy: quality < 2500 is BLOCKED;
  otherwise complete progress with quality >= 8000 is READY, complete progress is
  REVIEW, partial progress is ACTIVE, and zero progress is PENDING. FINALIZED jobs
  are immutable. Reply: `OK UPDATE id=.. status=.. progress=.. quality=.. attempts=..`
FINALIZE id=<id>
  Only READY can finalize. Score = floor((quality*6 + coverage*3 + efficiency)/10),
  where coverage = floor(translated*10000/total) and efficiency = max(0,10000-(attempts-1)*400).
  Reply: `OK FINALIZE id=.. status=FINALIZED score=..`
REMOVE id=<id>
  Removes any existing job, recording a rollback snapshot. Reply status=REMOVED.
ROLLBACK id=<id> steps=<1..10>
  Undoes the latest `steps` journal records for that id, restoring the oldest
  affected snapshot. If a snapshot does not exist, the job becomes absent.
  Insufficient history is `ERR HISTORY`. Reply: `OK ROLLBACK id=.. steps=.. status=..`
FILTER [lang=..] [status=..] [min=..] [max=..] [sort=id|quality|progress|chars|score]
       [order=asc|desc] [limit=<0..100>]
  Filters current jobs, applies inclusive quality bounds, sorts with id ascending as
  the deterministic tie-break, and emits up to limit `JOB` lines followed by
  `COUNT matched=.. shown=..`. Defaults: min=0, max=10000, sort=id, order=asc, limit=100.
REPORT
  Emits one `REPORT` aggregate line (jobs, active, finalized, coverage_bps,
  avg_quality, median_quality, p90_quality, mean_score, outliers) and one
  `TOP id=.. score=..` line. Empty data uses zeroes and id=NONE.
