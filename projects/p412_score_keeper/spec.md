# Score Keeper -- CLI Specification

Deterministic stdin -> stdout line protocol. One command per line, tokens separated by
single or repeated whitespace. Blank lines are ignored. `QUIT` or EOF exits with code 0.
Any invalid command prints `ERR <CODE>` on stdout and never crashes.

Scores are tracked in **integer points** (non-negative, validated). Elapsed game time is
tracked in **integer ticks** (1 tick = 1 simulated second). Team names are 1..16 chars of
`A-Z a-z 0-9 _`, unique case-insensitively.

## Commands

### INIT <home_team> <away_team> <period_ticks>
Create a fresh match. `period_ticks` integer in `1..100000`. Resets teams, events, undo
counter and clock.
- `OK MATCH home=<home> away=<away> period=<period_ticks>`
- `ERR INIT_ARGS` bad arity/syntax; `ERR INIT_RANGE` period/name out of range or equal names;
  `ERR STATE` a match is already active.

### TEAM <side> <new_name>
Rename the home (`HOME`) or away (`AWAY`) side. New name must differ from the other team.
- `OK TEAM side=<SIDE> name=<new_name>`
- `ERR TEAM_ARGS`, `ERR TEAM_RANGE`, `ERR TEAM_DUP`, `ERR STATE`

### SCORE <team> <points> <tick>
Record a scoring event for `team` (home or away name, case-insensitive).
`points` integer `0..1000`; `tick` integer `0..period`. Tick must be **strictly greater**
than the last recorded tick (strict non-decreasing timeline enforcement).
- `OK SCORE seq=<n> team=<name> total=<new_total> tick=<tick>`
- `ERR SCORE_ARGS`, `ERR SCORE_TEAM` unknown team, `ERR SCORE_POINTS`,
  `ERR SCORE_TICK` (out of range or not strictly increasing), `ERR STATE`

### UNDO [<count>]
Roll back the last `count` (default 1) scoring events across the whole match.
`count` integer `1..1000`; rolls back at most all events.
- `OK UNDO n=<actual> left=<remaining>`
- `ERR UNDO_ARGS`, `ERR UNDO_RANGE`, `ERR STATE`

### QUERY <what> [args]
- `QUERY SCORE <team>` -> `OK QUERY team=<name> score=<total> events=<count>`
- `QUERY LAST` -> last event, or `OK QUERY none` when empty:
  `OK QUERY team=<name> points=<p> tick=<t> seq=<seq>`
- `QUERY RANGE <lo> <hi>` -> events with `lo <= tick <= hi`:
  `OK QUERY n=<count> pts=<sum>` then one line per event `EV <seq> <team> <points> <tick>`
- `QUERY TOTAL` -> `OK QUERY home=<h> away=<a> diff=<h-a>` where diff may be negative.
- `ERR QUERY_ARGS`, `ERR QUERY_TEAM`, `ERR QUERY_RANGE`, `ERR STATE`

### RANK [<top_k>]
Rank the match teams by score descending, then event count descending, then name ascending.
`top_k` defaults to 2 and must be `1..64`.
Output header `OK RANK n=<teams_ranked>` then `ROW <pos> <name> <score> <events>` lines.
- `ERR RANK_ARGS`, `ERR RANK_RANGE`, `ERR STATE`

### STATS
- `OK STATS events=<n> home=<h> away=<a> lead=<abs_diff> mean=<mean> median=<med> max=<mx>`
  `mean` = floor(total_points / n) over all events (0 when n==0), `median` = lower median
  of event points sorted ascending (0 when n==0), `max` = max event points (0 when n==0).
  Then `BUCKET <points> <count>` lines for each distinct points value ascending.
- `ERR STATS_ARGS`, `ERR STATE`

### STATE
- `OK STATE home=<h> away=<a> tick=<last_tick> events=<n> undone=<u> period=<p>`
  `tick` is the last recorded tick, 0 when no events. `undone` is the cumulative count of
  events rolled back since INIT.
- `ERR STATE_ARGS`, `ERR STATE` when no match active.

### QUIT / EOF
Exit code 0.

## Error and state rules
Commands other than INIT/TEAM/QUIT/EOF require an active match (`ERR STATE`).
Unknown commands produce `ERR CMD`. All errors leave state untouched; exit code stays 0.
Scores are never negative; `diff` in QUERY TOTAL may be negative and is printed signed.
