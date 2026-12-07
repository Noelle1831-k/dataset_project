# Turbo Rally — Model-B specification

Pure stdin to stdout, one command per line. Tokens are whitespace separated;
arguments are `key=value`. Commands and keys are case-insensitive, values are
case-sensitive except enum values. Blank lines are ignored. `QUIT`, `EXIT` or
EOF terminate with status 0.

## Commands

- `REGISTER id=... [name=...] [class=buggy|truck|rally] [grip=0..100]
  [power=0..100] [mass=10..100] [durability=1..100]`
  Creates a unique vehicle. Defaults: name=id, class=rally, grip=60, power=65,
  mass=45, durability=70. Output: `OK REGISTER id=<id> class=<class>`.
- `TUNE id=... [grip=<signed delta>] [power=...] [mass=...] [durability=...]`
  Applies at least one delta; all resulting attributes are bounded. Output
  `OK TUNE id=<id> grip=.. power=.. mass=.. durability=.. tunes=<n>`.
- `RUN id=... stage=1..12 weather=dry|wet|mud|snow surface=1..5`
  Simulates one deterministic attempt. Time and wear use integer arithmetic.
  Output `OK RUN id=<id> stage=<n> weather=<w> status=finished|dnf time_ms=<n>
  wear=<n>`.
- `QUERY [class=...] [status=finished|dnf] [stage=...] [weather=...]
  [min_time=...] [max_time=...] [sort=time|id|stage|class] [order=asc|desc]
  [limit=1..100]`
  Filters result rows. Output a `RESULT` header followed by `ROW` lines.
- `ROLLBACK n=1..N` restores the snapshot taken before the n-th most recent
  successful mutation and discards later snapshots. Output `OK ROLLBACK depth=N`.
- `LEADERBOARD stage=... [class=...] [weather=...] [limit=1..100]`
  Ranks each vehicle's best finished attempt on the stage. Output a header and
  `RANK rank=<n> id=<id> time_ms=<n>` lines.
- `REPORT id=...` prints vehicle state and finish statistics: attempts,
  finishes, dnfs, best, integer mean, lower-middle median, nearest-rank p90,
  spread and outlier count.

## Deterministic run model

Weather code and penalties: dry=0/0ms, wet=1/3500ms, mud=2/7000ms,
snow=3/11000ms. Class penalties: rally=0, buggy=1000, truck=2500ms.

`jitter = (ascii_sum(id)*37 + stage*97 + surface*53) % 900`

`time_ms = 54000 + surface*2600 + (100-grip)*150 + (100-power)*110
           + mass*80 + weather_penalty + class_penalty + jitter`

`wear = surface*8 + weather_code*5 + mass//10`

An attempt is DNF when `wear > durability`; then time_ms is printed as 0.
Otherwise the result is finished. Each attempt is appended to the result log.

## Errors and exit status

Invalid input prints one line `ERR <CODE>` and never changes state. The process
always exits 0. Codes include SYNTAX, UNKNOWN_CMD, BAD_KEY, MISSING_ID,
UNKNOWN_ID, DUP_ID, BAD_CLASS, BAD_VALUE, BAD_WEATHER, BAD_STATUS, BAD_SORT,
BAD_ORDER, BAD_RANGE, EMPTY.

Snapshot depth is capped at 256; oldest snapshots are discarded when full.
