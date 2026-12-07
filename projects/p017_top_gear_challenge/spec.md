# Top Gear Challenge

Deterministic stdin/stdout racing simulation. Every run starts uninitialized. Blank lines
are ignored, unknown or malformed commands print one `ERR <CODE>` line and exit status is
always zero. `EOF` and `QUIT` terminate the program.

## Commands

- `INIT <track_len> <time_limit> <fuel_cap>` resets all state. Ranges: 10..100000,
  1..100000, 1..100000.
- `ADD <car_id> <top_speed> <efficiency>` registers a car. Speed 10..500, efficiency 1..100,
  id 1..16 ASCII letters/digits/underscore/hyphen, unique within the current garage.
- `TUNE <car_id> <top_speed> <efficiency>` updates an existing car with the same ranges.
- `RETIRE <car_id>` removes a car and increments the retired counter.
- `DRIVE <car_id> <gear>` advances one tick group. Gear is 1..5.
- `UNDO` restores the complete state before the most recent successful ADD/TUNE/RETIRE/DRIVE.
- `STATUS <car_id>` prints one car.
- `RANK` prints all cars in deterministic race order.
- `STATS` prints aggregate garage and performance values.
- `QUIT` exits with status 0.

## Drive arithmetic (all integer)

For a drive with gear `g`, speed `s`, efficiency `e`:

```
distance = (s * g + 9) // 10
fuel_used = max(1, (distance + e - 1) // e)
```

The drive is rejected before mutation if the car is already finished, if
`elapsed + g > time_limit`, or if `fuel < fuel_used`. Otherwise the car moves
`min(track_len, position + distance)` and spends the fuel and time.

Every newly reached cell is scanned. Positions divisible by 6 add 20 bonus points.
Positions divisible by 11 subtract 15 points, clamped at zero. Base distance points are
added before gate effects. A car whose position reaches `track_len` becomes finished.

## Outputs

```
OK INIT <L> <T> <F>
OK ADD <id>
OK TUNE <id> <speed> <eff>
OK RETIRE <id>
OK DRIVE <id> <pos> <elapsed> <fuel> <points> <FIN|RUN>
OK UNDO <label>
STATUS <id> <speed> <eff> <pos> <fuel> <elapsed> <points> <FIN|RUN>
RANK <count>
<rank> <id> <status> <pos> <points> <elapsed>
STATS <cars> <finished> <retired> <points> <distance> <avg> <median> <best_id> <best_points>
```

Ranking: finished cars first, by elapsed ascending, points descending, id ascending;
then unfinished cars by position descending, points descending, id ascending. Stats median
uses `(a + b) // 2` for even counts and best ties break on the lexicographically smallest id.

## Error codes

`NO_INIT`, `BAD_ARGS`, `BAD_ID`, `DUP_ID`, `NO_CAR`, `BAD_GEAR`, `NO_FUEL`, `NO_TIME`,
`FINISHED`, `EMPTY_HISTORY`, `HISTORY_FULL`, `CAPACITY`, `UNKNOWN`.
