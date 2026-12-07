# Music Loop Creator CLI

A deterministic, symbolic loop-arrangement engine. Reads one command per line
from stdin and writes one or more result lines to stdout. Blank lines are
ignored. `EOF` or `QUIT` stops the engine with exit code 0. Invalid input never
crashes: it prints `ERR <CODE>` and the session continues.

## Commands

### `TEMPO <bpm>`
Set the global tempo. `bpm` is an integer in `40..300`. Prints `OK TEMPO <bpm>`.
Errors: `ERR ARGS`, `ERR RANGE`.

### `ADD <id> <instrument> <pattern>`
Create a loop track. `id` is 1..16 chars of `[A-Za-z0-9_-]` and must be unique
(max 200 live tracks). `instrument` is one of `drum`, `bass`, `keys`, `lead`,
`pad` (case-insensitive). `pattern` is a comma separated list of 1..32 steps,
each `<pitch>:<beats>` with pitch `0..127` and beats `1..8`; the summed beats
must not exceed 256. Bars are `ceil(beats/4) = (beats + 3) / 4`.
Prints `OK ADD <id> <beats> <bars>`.
Errors: `ERR ARGS`, `ERR ID`, `ERR EXISTS`, `ERR FULL`, `ERR INSTRUMENT`,
`ERR PATTERN`.

### `SET <id> <field> <value>`
Update one field of a live track. Fields:
`gain` (`0..100`), `active` (`0`/`1`), `instrument` (valid instrument),
`pattern` (valid pattern, recomputes beats and bars). Prints `OK SET <id> <field>`.
Errors: `ERR ARGS`, `ERR NOID`, `ERR FIELD`, `ERR VALUE`.

### `DEL <id>`
Delete a live track. Prints `OK DEL <id>`. Errors: `ERR ARGS`, `ERR NOID`.

### `UNDO <n>`
Replay `n` (1..1000) inverse mutations, newest first. Prints
`OK UNDO <requested> <applied>` where `applied` may be smaller than requested.
Undo itself is never recorded. Errors: `ERR ARGS`, `ERR RANGE`.

### `LIST <instrument|*> <minbars> <order>`
Filter tracks by instrument and minimum bars, then sort. `order` is `id`
(ascending id), `beats` (descending beats, then id), or `bars` (descending bars,
then beats, then id). Prints one `TRACK <id> <instrument> <beats> <bars> <gain>
<active>` line per match followed by `END <count>`.
Errors: `ERR ARGS`, `ERR INSTRUMENT`, `ERR RANGE`, `ERR ORDER`.

### `STATS`
Aggregate over all tracks, printing
`STATS <count> <total_beats> <mean_beats> <median_beats> <active_count> <tempo> <total_ms>`.
`mean_beats` is integer floor division. `median_beats` is the middle value for
odd counts and the floor average of the two middle values for even counts.
`total_ms = total_beats * 60000 / tempo` using integer floor division.
Errors: `ERR ARGS`.

Unknown commands print `ERR CMD`.
