# Transportation Scheduler

A deterministic stdin/stdout engine for registering transport options and building
efficient schedules. Every route has an id, origin, destination, mode, distance,
base duration, cost in cents, and traffic level (0..100).

Commands:
- `ADD id origin destination mode distance duration cost traffic`
- `UPDATE id duration cost traffic`
- `DEL id`
- `QUERY origin destination max_cost`
- `SCHEDULE origin destination max_cost k`
- `UNDO`
- `STATS [ALL|WALK|BUS|METRO|CAR|BIKE]`

Effective minutes are `duration + floor(duration * traffic / 100)`. Schedule score
is `effective * 1000 + cost`; ties use mode priority (METRO, BUS, BIKE, CAR, WALK),
then id. Query results are ordered by id. Invalid commands print `ERR <CODE>` and
never terminate the process. `QUIT`, blank input, or EOF exits 0.
