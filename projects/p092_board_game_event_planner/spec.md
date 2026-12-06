# Board Game Event Planner — CLI contract

Engine reads one command per line from stdin, writes result lines to stdout.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.

## Entities
- EVENT `<eid> <title> <date> <capacity> <minutes>` — date is an integer `YYYYMMDD`
  in `20000101..21001231` with month `01..12`, day `01..31`; capacity `1..500`;
  minutes `30..1440`. Event ids must be unique.
- PLAYER `<pid> <name> <tier>` — tier `1..5`; player ids unique.
- GAME `<gid> <title> <minp> <maxp> <minutes> <complexity>` — `minp 1..8`,
  `maxp minp..12`, minutes `10..600`, complexity `1..10`; game ids unique.
  Title must be a word token `[A-Za-z0-9_-]{1,24}`.
- JOIN `<eid> <pid> [pref]` — pref `0..2` defaults to `0`; capacity is enforced.
- LEAVE `<eid> <pid>` — removes an attendee.
- ASSIGN `<eid> <gid>` — one session per event; party size must fit the game
  range and the game duration must not exceed the event duration.
- RECOMMEND `<eid> [k]` — top `k` (default 3, range `1..10`) games for the
  current party; ranked by integer score, then duration, then gid.
- QUERY `<eid>` — roster ordered by tier desc, then pid asc.
- STATS — global counters and integer mean party size (scaled by 1000).
- UNDO — restores the state prior to the last successful mutation.

Every failure prints a single `ERR <CODE>` line and keeps exit code 0.
Codes: BAD_ARGS, UNKNOWN_CMD, DUP_ID, NO_EVENT, NO_PLAYER, NO_GAME,
EVENT_FULL, ALREADY_JOINED, NOT_ATTENDEE, GAME_FIT, SESSION_EXISTS,
NO_ATTENDEES, NO_UNDO.

## Recommendation score (all integer, non-negative operands)
`fit = max(0, 100 - abs(2*party - (minp + maxp)))`
`target = (avg_tier_milli * 2 + 500) // 1000` where `avg_tier_milli` is the
integer mean tier scaled by 1000.
`cx = max(0, 50 - 5 * abs(complexity - target))`
`dur = (event_minutes - game_minutes) * 100 // event_minutes`
`score = fit * 3 + cx * 2 + dur`
