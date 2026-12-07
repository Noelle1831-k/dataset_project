# Sport Event Organizer (Model-B reference spec)

Deterministic stdin -> stdout line protocol. Blank lines are ignored. Every
successful command prints one `OK ...` header line (plus optional `ROW`/`EV`/
`RANK` detail lines). Every invalid command prints exactly one `ERR <CODE>`
line and processing continues. `EXIT` or `QUIT` stops with exit code 0, as
does EOF.

## Commands

- `EVENT id=E1 sport=SOCCER capacity=8 fee=1500`
  Create an event. `sport` in {SOCCER,HOOPS,TENNIS,RELAY}; `capacity` 1..32;
  `fee` 0..100000 integer cents. At most 32 events.
- `TEAM event=E1 team=T1 seed=1`
  Register a team. `seed` 1..32 and 1..capacity, unique inside the event.
  Event capacity limits roster size.
- `REF event=E1 ref=R1 grade=3`
  Assign a referee. `grade` 1..5, unique id inside the event, at most 4 refs.
- `FIXTURE event=E1 fixture=F1 home=T1 away=T2 ref=R1 slot=7`
  Schedule a match. Teams and referee must belong to the event, `home` and
  `away` must differ, `slot` 1..99 unique inside the event, at most 64
  fixtures per event.
- `PLAY fixture=F1 home_score=2 away_score=1`
  Record a final score (0..99 each) for a `SCHED` fixture. Winner gets 3
  points, both teams get 1 on a draw. A fixture may only be played once.
- `ROLLBACK n=2`
  Undo the last `n` successful mutations (EVENT/TEAM/REF/FIXTURE/PLAY).
  `n` is 1..99; the actual undone count is reported.
- `REPORT kind=event event=E1` | `kind=table event=E1` |
  `kind=stats` | `kind=filter [sport=...] [status=...]` |
  `kind=top event=E1 [k=3]`
  Read-only reporting: event summary, standings table (points, goal
  difference, goals for, seed, id), global integer rollups, event filter, or
  a top-K scoring leaderboard.

## Derived status

`LIVE` when the event has at least one final fixture, else `FULL` when the
roster reached capacity, else `OPEN`.

## Error codes

`SYNTAX` (malformed line/unknown command), `ARG` (missing/extra/bad value),
`DUP` (duplicate identifier), `NOTFOUND` (unknown entity), `LIMIT` (capacity
or count ceiling), `STATE` (fixture already played).

Ids are 1..16 chars, start with an uppercase letter, then use uppercase
letters, digits, `_` or `-`. All arithmetic is exact integer arithmetic;
`mean_bp` is `goals*10000//final` (floor), and `median` is the lower median.
