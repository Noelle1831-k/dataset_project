# Racing Challenge (Model-B)

Deterministic stdin -> stdout racing competition engine.

## Protocol

One command per line using `NAME key=value ...`. Blank lines are ignored.
`EXIT` or `QUIT` ends the stream with status 0. Unknown commands and invalid
arguments print exactly one `ERR <CODE>` line and keep the engine alive.

Error codes: `SYNTAX`, `ARG`, `RANGE`, `UNKNOWN`, `DUPLICATE`, `NOT_FOUND`,
`EMPTY`.

## Domain

Racers have `id`, `track` (city|desert|alpine), `vehicle` (bolt|comet|titan),
`skill` (0..100), `fuel` (0..1000), `boost` (0..20), progress in basis points
(0..10000), status (active|finished), elapsed ticks, and finish tick.

Progress is exact integer arithmetic. A tick adds the vehicle pace plus the
track adjustment plus `skill // 10`. A normal tick spends 5 fuel; a dry tank
halves the power (minimum 1). A booster adds 15 power, spends 10 extra fuel,
and consumes one charge. Finished racers stop at progress 10000.

## Commands

- `REGISTER id=<text> track=<choice> vehicle=<choice> [skill=N] [fuel=N] [boost=N]`
  creates a racer; defaults are skill 50, fuel 100, boost 0.
- `TUNE id=<text> [skill=N] [fuel=N] [boost=N]` updates at least one attribute.
- `ADVANCE steps=<1..100>` advances every active racer; requires an active racer.
- `REMOVE id=<text>` deletes a racer.
- `ROLLBACK steps=<1..50>` restores the last successful state mutations.
- `LEADERBOARD [track=...] [vehicle=...] [status=...] [top=1..100]` lists ranked racers.
- `REPORT [track=...] [vehicle=...]` prints aggregate progress statistics.

Finished racers rank before active racers. Finished racers sort by finish tick,
then id; active racers sort by progress descending, then id.

## Determinism

There is no clock, randomness, file I/O, or floating point. All divisions are
non-negative integer floor divisions. Malformed input never terminates the CLI.
