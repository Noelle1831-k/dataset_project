# Board Game Event Planner (Model B)

A deterministic stdin/stdout planner for board-game meetups. Every command is one
line of whitespace-separated `key=value` fields. Blank lines are ignored and
`EXIT` or `QUIT` stops the engine with status 0. Invalid input never stops the
engine: it emits `ERR <CODE>` and processing continues.

## Commands

- `EVENT id=<word> name=<word> day=<1..365> duration=<1..720> capacity=<1..64>`
  Creates an event and prints `EVENT <id> day=<day> duration=<d> capacity=<c>`.
- `GAME id=<word> name=<word> min=<1..32> max=<min..32> minutes=<1..600> complexity=<1..5>`
  Adds a game to the catalog and prints its canonical player range and metrics.
- `JOIN event=<id> player=<word>` Adds one unique attendee, subject to capacity.
- `PLAN event=<id> game=<id>` Plans one eligible game for the event. The attendee
  count must fit the game's player range, the event must be long enough, and a
  game can be planned at most once per event. Sequence numbers are global and
  monotonically increasing.
- `CANCEL event=<id> player=<word>` Removes an attendee without retracting plans.
- `CANCEL event=<id> seq=<n>` Removes a planned session and its rollback record.
- `REPORT event=<id> [maxcomplexity=<1..5>] [maxminutes=<1..600>]`
  Prints integer report metrics, eligible unplanned game recommendations sorted
  by `(complexity, minutes, game id)`, and the top three sessions sorted by
  `(complexity desc, minutes desc, game id)`.
- `UNDO event=<id>` Rolls back the most recent surviving plan for that event.

## Deterministic formatting

- All arithmetic is integer arithmetic. `complexity_bp` is
  `floor(sum(complexity) * 10000 / plans)`; empty reports use `0`.
- Median game length is the lower value for even-sized samples: values are
  sorted and index `count // 2` is selected.
- Errors are exactly `ERR CODE`, where CODE is one of `BAD_SYNTAX`, `BAD_ARG`,
  `UNKNOWN_COMMAND`, `NOT_FOUND`, `DUPLICATE`, `CAPACITY`, `DUPLICATE_PLAYER`,
  `PLAYER_RANGE`, `DURATION`, `GAME_PLANNED`, `MISSING_ATTENDEE`, `NO_PLAN`.
- Words contain only ASCII letters, digits, `_` and `-`. Integers have an
  optional sign, no whitespace or underscores, and must be in range.

## Example

```
EVENT id=e1 name=spring day=12 duration=180 capacity=6
GAME id=g1 name=Azul min=2 max=4 minutes=45 complexity=2
JOIN event=e1 player=ana
JOIN event=e1 player=bo
PLAN event=e1 game=g1
REPORT event=e1
UNDO event=e1
EXIT
```
