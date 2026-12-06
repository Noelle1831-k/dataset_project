# City Sprint CLI Specification

Deterministic, integer-only stdin/stdout simulation of a city sprint race.
All distances are integer metres, all car attributes are integers, and all
ranking ties are broken by ascending racer id.

## State

- `capacity`: 1..64 racers, assigned by `INIT`.
- `elapsed`: total completed ticks.
- `racers`: records `{id, name, speed, handling, stamina, progress, finished, finish_tick}`.
- `TRACK_LEN = 5000`.
- History keeps up to 32 whole-state snapshots. When full, the oldest is dropped.

## Commands

Every successful command prints one or more deterministic lines. Invalid input
prints exactly `ERR <CODE>` and the process continues with exit code 0.

- `INIT <capacity>`: reset the race, racers, elapsed and history. Prints `OK init <capacity>`.
- `ADD <id> <name> <speed> <handling> <stamina>`: add a racer. `id` is a unique
  positive integer, `name` is 1..20 alphanumeric/underscore characters, `speed`
  is 100..400, `handling` is 0..10, `stamina` is 0..100. Prints `OK add <id>`.
- `DEL <id>`: remove a racer. Prints `OK del <id>`.
- `STEP <ticks>`: advance 1..200 ticks. Prints `OK step <ticks> finished=<n> leader=<id|->`.
- `QUERY <id>`: print `RACER <id> <name> <progress> <stamina> <finished0/1> <finish_tick>`.
- `QUERY ALL [min_progress]`: print `COUNT <n>` then the matching racers sorted
  by ascending id in the same `RACER` format. Default `min_progress` is 0.
- `RANK <k>`: print `RANK <count>` then up to `k` lines
  `<place> <id> <progress> <FIN|RUN>`, sorted by finish tick then id for
  finished racers, and by progress descending then id for active racers.
- `UNDO`: restore the state before the most recent successful ADD, DEL or STEP.
  Prints `OK undo <KIND>`.
- `STATS`: print `STATS racers=<n> total=<sum> avg=<total//n> finished=<n> leader=<id|-> best=<progress>`.
- `QUIT`: stop reading stdin. EOF also exits successfully.

Blank lines are ignored.

## Tick Model

For each tick, snapshot every racer's progress at the start of the tick. Every
active racer then receives:

- base `speed`, plus `stamina // 20`;
- a traffic penalty of `40 - handling * 3` when `(elapsed + tick + id) % 5 == 0`
  (clamped at zero);
- a drafting bonus of 10 when another active racer is 1..120 metres ahead at
  the start of the tick;
- a minimum gain of 1 metre.

After moving, stamina decreases by 1 if positive. A racer reaching 5000 metres
is marked finished with the current absolute tick as `finish_tick`; finished
racers no longer move.

## Error Codes

`SYNTAX` (argument count or name shape), `ARG` (bad number or out-of-domain
value), `STATE` (no INIT yet), `DUP` (duplicate id), `FULL` (capacity reached),
`NOTFOUND` (unknown racer), `EMPTY` (nothing to undo), `UNKNOWN` (unknown command).
