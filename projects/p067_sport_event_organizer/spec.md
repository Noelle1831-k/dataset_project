# Sport Event Organizer CLI

Pure stdin/stdout, one command per line, blank lines ignored. `QUIT` or EOF exits 0.
All failures print one `ERR <CODE>` line and keep the process alive. Commands other than
`INIT` and `QUIT` are rejected with `ERR INIT` before initialization.

## State

An event stores: positive integer id, sport word, integer date, location word, player
capacity, registered team ids (each with a player count), optional referee, and one final
result. At most 64 events, 16 teams per event, and 512 undo records.

## Commands

- `INIT` — reset events and undo history; prints `OK`.
- `ADD_EVENT <id> <sport> <date> <location> <capacity>` — add an open event.
- `REGISTER <event_id> <team_id> <players>` — register one unique team while total
  registered players stays at or below capacity.
- `ASSIGN <event_id> <referee>` — assign an official once.
- `RESULT <event_id> <home_score> <away_score>` — finalize a played event that has at
  least two teams and a referee.
- `REMOVE <event_id>` — delete an event; undo restores its full snapshot.
- `LIST ALL` | `LIST SPORT <name>` | `LIST DATE <date>` | `LIST LOC <location>` —
  print `LIST count=N` then events sorted by date then id.
- `STATS` — print aggregate counters, integer average players per registered team, and
  the highest-scoring played event (total points, then smaller id).
- `UNDO` — invert the latest successful state-changing command.

## Errors

`SYNTAX`, `ARG`, `UNKNOWN`, `INIT`, `DUP`, `NOT_FOUND`, `CAPACITY`, `CONFLICT`,
`STATE`, `EMPTY`. Syntax covers arity/non-integer tokens; ARG covers out-of-range or
malformed words. Numeric domains: id 1..999999, date 1..99991231, capacity 1..1000,
players 1..100, scores 0..1000.

## Event line

`EVENT <id> <sport> <date> <location> <capacity> <teams> <referee|-> <status> <home>-<away>`

Status is `PLAYED`, `FULL`, or `OPEN`; unplayed scores are `0-0`.
