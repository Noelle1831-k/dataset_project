# p404 Medical Health Tracker

Headless stdin/stdout protocol. Blank lines are ignored; `QUIT` or EOF exits 0.
Successful mutations return `OK`; every invalid input prints one `ERR <CODE>` and processing continues.

## Record
`id` positive integer, unique. `date` is YYYYMMDD between 19000101 and 29991231 and a real calendar date.
`steps` 0..100000, `sleep` 0..1440 minutes, `calories` 0..10000, `stress` 1..10.
Wellness score (0..100) is integer-only:
`steps_pts = min(steps,10000)*30//10000`;
`sleep_pts = sleep*30//480` when sleep<=480 else `max(0, 30-(sleep-480)*30//480)`;
`cal_pts = calories*20//2000` when calories<=2000 else `max(0, 20-(calories-2000)*20//2000)`;
`stress_pts = (10-stress)*20//9`. Score is the sum.

## Commands
- `ADD id date steps sleep calories stress` -> `OK ADD id`; duplicate -> `ERR DUP`.
- `UPDATE id field value` (field is steps|sleep|calories|stress) -> `OK UPDATE id field value`; missing -> `ERR NOT_FOUND`.
- `DEL id` -> `OK DEL id`; missing -> `ERR NOT_FOUND`.
- `UNDO k` -> `OK UNDO done`, undo up to k latest successful mutations; k>0. Empty history -> `ERR HISTORY`.
- `LIST from to` -> `LIST n`, then `REC id date steps sleep calories stress score` sorted by date then id.
- `RANK k metric` (metric steps|sleep|calories|stress|score) -> `RANK n`, then `TOP pos id value`; metric descending, id ascending tie-break.
- `STATS from to` -> `STATS n`; if n>0 also TOTAL lines for four measures, AVG steps, AVG score, MEDIAN steps, OUTLIERS steps, BEST score/id, WORST score/id.
  Median is the middle value (odd) or floor of the two middle values' average (even).
  An outlier is a step count with `2*steps > 3*avg_steps`. `BEST`/`WORST` break ties by smaller id.

## Error codes
`ERR CMD`, `ERR ARG`, `ERR DATE`, `ERR DOMAIN`, `ERR DUP`, `ERR NOT_FOUND`, `ERR HISTORY`, `ERR RANGE`.
