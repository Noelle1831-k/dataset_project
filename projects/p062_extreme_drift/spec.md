# Extreme Drift CLI

Deterministic turn-based drift championship. Input is whitespace-tokenized
lines on stdin; each non-blank line is one command. Output is one or more
lines on stdout. EOF and `QUIT` terminate with exit code 0. Invalid commands
print `ERR <CODE>` and never terminate the program.

## Commands

- `INIT <track_grip> <difficulty>`: create an empty session. track_grip is
  1000..9000, difficulty is 1..5. Clears cars, runs, and undo history.
- `ADD <car_id> <power> <grip> <weight>`: register a car. id is 1..16 ASCII
  alphanumeric/underscore characters. power/grip are 100..900; weight is
  800..2000.
- `TUNE <car_id> <power> <grip> <weight>`: replace all three tunable values.
- `DEL <car_id>`: remove a car and all of its runs. The deletion is undoable.
- `RUN <run_id> <car_id> <angle>...`: score one drift run with 1..5 signed
  corner angles in -180..180, excluding zero. Run ids are unique.
- `UNDO <n>`: reverse the last n successful state transitions (clamped to
  available history), n in 1..100.
- `TOP <k> [min_score]`: rank cars by best run score descending, then id
  ascending. Print up to k entries; min_score defaults to 0.
- `STATS`: print aggregate session totals, integer average, best score, and
  the leading car.
- `QUIT`: exit successfully.

## Scoring

Every corner uses the car's power, grip, and weight, the track grip,
difficulty, angle magnitude, and a rolling same-direction combo (capped at 4).
Extreme angles (greater than car grip) receive a control haircut, while
70/120-degree threshold bonuses reward committed lines. Runs with at least
three corners receive a flow bonus. All arithmetic is integer and every
accumulator is non-negative.

## Errors

`BAD_ARGS`, `NO_INIT`, `DUP_CAR`, `NO_CAR`, `DUP_RUN`, `UNKNOWN_CMD`, and
`LIMIT` are emitted as `ERR <CODE>` on stdout with exit code 0.
