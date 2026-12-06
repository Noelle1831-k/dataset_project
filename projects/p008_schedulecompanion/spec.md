# ScheduleCompanion — CLI Spec

Line protocol: one command per line, tokens separated by whitespace. Blank lines ignored.
`EOF` or `QUIT` exits 0. Every invalid input prints `ERR <CODE>` and the engine continues, exit code stays 0.

Task record: id (int >=1), title (string, no spaces), priority p (0..10), duration d (1..480 minutes),
slot s (0..1440 start minute), progress g (0..100 percent). New tasks start with slot=0, progress=0.

## Commands
- `ADD <id> <title> <priority> <duration>` — create task (g=0,s=0). ERR DUP_ID if id exists.
  ERR BAD_ID (id<=0/non-int), ERR BAD_INT (priority/duration non-int), ERR RANGE (priority not 0..10 or duration not 1..480), ERR BAD_TITLE (empty).
- `SET <id> <field> <value>` — field in `title|priority|duration|slot|progress`. Validates like ADD. ERR NO_ID.
- `DEL <id>` — remove task. ERR NO_ID.
- `ALLOC` — assign slots to unallocated tasks (slot==0) with deterministic greedy scheduling:
  score = priority*100 + progress_weight where progress_weight = 100 - progress (lower progress first),
  tie-break: smaller duration, then smaller id. Pack sequentially from minute 0; overlapping tasks are skipped
  and retried after each conflict. Outputs each newly assigned `ALLOC <id> <start> <end>` then `ALLOC_DONE <count> <last_end>`.
- `PROGRESS <id> <delta>` — progress += delta clamped to [0,100]; ERR NO_ID/BAD_INT. Marks `status` derived:
  <30 "plan", <70 "active", <100 "progressing", ==100 "done". Output `PROGRESS <id> <progress> <status>`.
- `RECOMMEND <k>` — top-k by score = priority*1000 + (100-progress)*5 + (duration<=60?50:0); tie: smaller duration, then id.
  Output `RECOMMEND <n>` then `REC <rank> <id> <score> <title>`.
- `QUERY <status> <lo> <hi>` — status in plan|active|progressing|done; list tasks whose status matches and progress in [lo,hi]
  ordered by priority desc, progress desc, id asc. Output `QUERY <count>` then `Q <id> <priority> <progress> <title>`.
- `STATS` — Output `STATS <count> <avg_priority> <avg_progress> <total_duration> <allocated>`
  then per-status counts `S plan=<a> active=<b> progressing=<c> done=<d>`.
- `REPORT` — Output `REPORT <n>` then two lines `LOAD <minute> <count>` for each 120-min bucket 0..1440 (12 buckets)
  counting allocated tasks starting in bucket, then `BUSIEST <minute> <count>`.
- `UNDO` — undo last mutating command (ADD/SET/DEL/ALLOC/PROGRESS). Stack of 100. ERR EMPTY if none. Output `UNDO <op>` (op name).
  Re-ADD preserves slot/progress.

## Formatting
Floats printed with 2 decimals, negative zero normalized. Averages over empty set print `0.00`.
Field-level errors: unknown command -> `ERR UNKNOWN`, wrong arg count -> `ERR ARGS`, non-integer -> `ERR BAD_INT`.
