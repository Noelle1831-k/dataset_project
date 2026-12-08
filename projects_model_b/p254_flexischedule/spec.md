# FlexiSchedule line protocol

Input is UTF-8 stdin, one command per line. Blank lines are ignored. Commands are
space-separated; every argument is `key=value`. Output is deterministic,
integer-only lines on stdout. Invalid input prints `ERR <CODE>` and processing
continues with exit status 0. `EXIT`, `QUIT` and EOF terminate successfully.

## Commands

- `REGISTER id=<1..999999> title=<1..24 alnum/_/-> priority=<1..5> duration=<5..480, multiple of 5> window=<start-end> category=<WORK|LEARN|HEALTH|PERSONAL> [status=<ACTIVE|DONE>]`
  Requires a free interval and returns `OK REGISTER id=<id> slot=<start>-<end> status=<status>`.
- `UPDATE id=<id> [title=] [priority=] [duration=] [window=] [category=] [status=]`
  Mutates one entity. Window/duration/status changes cause deterministic earliest-fit
  reallocation from the start of the availability window against ACTIVE reservations.
  Returns `OK UPDATE id=<id> slot=<start>-<end> status=<status>`.
- `REMOVE id=<id>` -> `OK REMOVE id=<id> remaining=<count>`.
- `ROLLBACK steps=<1..history>` restores the snapshot before that many successful
  mutations. -> `OK ROLLBACK steps=<n> remaining=<count>`.
- `FILTER [category=] [status=] [priority=] [priority_min=] [priority_max=] [window=s-e] [min_slack=<n>]`
  Uses exact/range/window-overlap predicates. Tasks sort by allocated start (NONE last),
  priority descending, duration descending, then id. Each match is printed as
  `TASK id=.. title=.. priority=.. duration=.. category=.. status=.. slot=s-e|NONE slack=..`
  followed by `COUNT n=<matches>`.
- `LEADERBOARD metric=<priority|duration|start|slack> [k=<1..10>] [category=] [status=]`
  emits `RANK pos=.. id=.. title=.. value=..` then `COUNT n=..`.
- `REPORT` emits total/active/done counts, ACTIVE occupancy basis points over 1440,
  mean priority basis points, lower median duration, nearest-rank p90 duration and
  the earliest/latest ACTIVE starts.
- `EXIT`/`QUIT` stop with no extra output.

Codes: `E_SYNTAX`, `E_ARGS`, `E_VALUE`, `E_DUP`, `E_NOTFOUND`, `E_FULL`, `E_RANGE`.
Windows are half-open integer minute ranges in `[0,1440]`; `start < end` and
`duration <= end-start`. ACTIVE reservations never overlap.
