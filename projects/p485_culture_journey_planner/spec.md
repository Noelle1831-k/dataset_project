# Culture Journey Planner — line protocol spec

One command per line on stdin, one or more result lines on stdout. Blank lines are
ignored. `QUIT` or EOF terminates with exit code 0. Every rejected command prints a
single `ERR <CODE>` line and the process keeps running.

## Commands

- `ADD_SITE <site_id> <country> <kind> <rating> <fee_cents> <duration_min>`
  kind is one of landmark, museum, festival, event. rating 0..10000,
  fee 0..1000000, duration 1..100000. Duplicate id -> `ERR DUP_ID`.
  Success -> `OK SITE <site_id>`.
- `ADD_TRIP <trip_id> <country> <start_day> <days> <budget_cents>`
  start_day 0..36500, days 1..60, budget 0..100000000.
  Success -> `OK TRIP <trip_id>`.
- `PLAN <trip_id> <site_id> <day>` where day is a 0-based offset inside the trip.
  Checks: site country must equal trip country (`ERR COUNTRY`), day in range
  (`ERR DAY`), no duplicate site in the trip (`ERR DUP_VISIT`), sum of durations
  already planned on that day plus the new duration must stay <= 480 minutes
  (`ERR FULL`), total fees must stay <= budget (`ERR BUDGET`).
  Success -> `OK <visit_count> <spent_cents>`.
- `UNPLAN <trip_id> <site_id>` -> `OK <visit_count> <spent_cents>`.
- `RATE <site_id> <rating>` -> `OK <rating>`.
- `UNDO` reverts the most recent successful mutation -> `OK <ACTION>`.
  Empty history -> `ERR NO_UNDO`.
- `QUERY <trip_id>` prints:
  `TRIP <id> <country> <days> <spent> <visits>` then one
  `V <day> <site> <kind> <rating> <fee> <duration>` per visit,
  ordered by day asc, rating desc, site_id asc.
- `TOP <k> [country] [kind]` prints `TOP <n>` then `R <rank> <site> <value> <rating>`
  ordered by value desc, fee asc, site_id asc where
  `value = (rating * 1000) // (duration + 50)`.
- `STATS [country]` prints one line
  `STATS n=<n> avg=<a> med=<m> min=<mn> max=<mx> fee=<f> dur=<d> kinds=<k> etq=<e>`
  with floor mean, lower median, and an etiquette index derived from kind weights.
- `FIND <country> <kind|*> <max_fee> <min_rating>` prints `FIND <n>` then
  `F <site> <rating> <fee> <duration>` ordered by rating desc, site_id asc.

## Error codes

SYNTAX, ARG, UNKNOWN, DUP_ID, LIMIT, NO_SITE, NO_TRIP, KIND, RANGE, COUNTRY,
DAY, DUP_VISIT, FULL, BUDGET, NO_VISIT, NO_UNDO.

All arithmetic is exact integer arithmetic on non-negative values; there is no
floating point and no wall-clock or random input.
