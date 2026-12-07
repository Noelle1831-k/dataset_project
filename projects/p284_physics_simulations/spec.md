# Physics Simulations CLI

Integer-only virtual physics worlds. One command per non-empty input line; output is line based.

## Model
An environment has width, height, gravity, friction (basis points), a tick counter, and up to 200 bodies.
A body has id, mass, position, velocity, and persists until deleted or rolled back.
All arithmetic is signed 64-bit integer arithmetic. No floating point is used.

## Commands
- `ENV CREATE <env> <width> <height> <gravity> <friction>`
  Width/height 1..1000000; gravity -1000..1000; friction 0..10000.
- `ENV DELETE <env>` / `ENV SHOW <env>`
- `BODY ADD <env> <id> <mass> <x> <y> <vx> <vy>`
  Mass 1..1000; x inside width; y inside height; |velocity| <= 100000.
- `BODY SET <env> <id> <mass> <x> <y> <vx> <vy>` / `BODY DEL <env> <id>`
- `STEP <env> <ticks>` applies gravity, horizontal friction, position updates and wall reflection `ticks` times (1..1000).
- `QUERY BODY <env> <id>`
- `QUERY LIST <env> <order> <limit>` order is id|x|y|speed|energy, ascending, ties by id.
- `QUERY RANGE <env> <min_x> <max_x>` inclusive x-band, sorted by x then id.
- `RANK <env> <metric> <limit>` metric is energy|mass|speed, descending, ties by id.
- `STATS <env>` reports integer aggregates.
- `UNDO <env> <count>` restores the last count snapshots taken before successful BODY and STEP mutations.
- `QUIT` or EOF exits 0. Blank lines are ignored.

## Physics step
For each tick and body: `vy += gravity`; then horizontal velocity is reduced toward zero by
`abs(vx) * (10000 - friction) / 10000` using floor on the non-negative magnitude; then x and y move
by vx and vy. A position outside the box is reflected repeatedly (`x = -x` or `2*width - x`) and the
corresponding velocity is negated. mass and vertical motion are unchanged by friction.

## Output and errors
Successful mutations print `OK ...`; queries print `ROW ...` or `ENV ...`; every multi-row query ends with `END <count>`.
Errors print `ERR <CODE>` and do not mutate state. Codes include SYNTAX, UNKNOWN, RANGE, ENV_EXISTS,
NO_ENV, BODY_EXISTS, NO_BODY, CAPACITY, HISTORY. Exit status is always 0.
