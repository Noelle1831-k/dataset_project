# Video Caption Generator — Model B

Headless line protocol. Each nonblank line is one command; tokens are `KEY=VALUE` with single spaces.
`EXIT`, `QUIT`, or EOF stops with status 0. Invalid input emits one `ERR <CODE>` line and never crashes.

## Commands
- `REGISTER vid=<tag> dur_ms=<int> lang=<tag>` — create a video (unique id, 1..3600000 ms, tokens 1..24 alnum/_). `OK REGISTER <vid>`
- `CAPTION vid=<id> start_ms=<int> dur_ms=<int> text=<tag>` — add a non-overlapping cue inside the video. `OK CAPTION <vid> <start> <end>`
- `REVISE vid=<id> start_ms=<int> text=<tag>` — replace cue text. `OK REVISE <vid> <start>`
- `REMOVE vid=<id> start_ms=<int>` — delete cue. `OK REMOVE <vid> <start>`
- `REPORT vid=<id>` — `REPORT vid=<id> dur_ms=<n> cues=<n> cov_bp=<n> chars=<n> gaps=<n>`
- `LEADERBOARD metric=<cues|coverage|chars> limit=<1..100> [lang=<tag>] [min_ms=<int>] [max_ms=<int>]`
  Emits `RANK <pos> vid=<id> cues=<n> cov_bp=<n> chars=<n>` lines then `END count=<k>`; empty emits `LEADERBOARD empty`.
- `ROLLBACK steps=<0..>` — replay inverse snapshots, newest first. `OK ROLLBACK <applied>`

Coverage is `sum(cue durations)*10000 // video duration`. Ranking is metric descending then `vid` ascending.
Errors: `SYNTAX`, `ARG`, `EXISTS`, `NOT_FOUND`, `RANGE`, `OVERLAP`, `CMD`, `STATE`.
