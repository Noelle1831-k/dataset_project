# Traffic Watcher

A deterministic stdin/stdout traffic monitoring engine. Lines are commands;
blank lines are ignored. `QUIT` or end of input exits with status 0.

## Model

A road segment stores: id, name, lanes (1..8), length metres (10..100000),
speed limit km/h (10..160), observed hourly volume, occupancy basis points
(0..10000), incident count (0..5), congestion score (0..10000), delay seconds.

`capacity = lanes * 1800` vehicles/hour.
`flow = min(10000, volume * 10000 / capacity)` (integer division).
`score = min(10000, (2 * flow + 3 * occupancy) / 5 + incidents * 500)`.
`delay = length * 36 * score / (speed * 100000)` seconds.
Status: score < 2500 FREE, < 5000 MODERATE, < 7500 HEAVY, otherwise SEVERE.

## Commands

- `ADD <id> <name> <lanes> <length> <speed>` creates an empty segment.
  Output: `OK ADD <id> <score> <STATUS>`
- `UPD <id> <lanes> <length> <speed>` updates geometry; observation data remains.
  Output: `OK UPD <id> <score> <STATUS>`
- `DEL <id>` deletes a segment. Output: `OK DEL <id>`
- `OBS <id> <volume> <occupancy> <incidents>` records traffic and recomputes.
  Output: `OK OBS <id> <score> <STATUS> <delay>`
- `TOP <k> [status]` ranks matching segments by score descending, id ascending.
  Uses positions starting at 1. Output lines: `RANK <pos> <id> <score> <STATUS> <delay> <incidents>`.
  Prints `NONE` when no segment matches.
- `STATS` reports `STATS <n> <avg> <median> <max> <delay_total> <incidents> <FREE> <MODERATE> <HEAVY> <SEVERE>`.
  Averages and medians use integer floor.
- `UNDO` restores the state before the latest successful mutation.
  Output: `UNDO <ACTION>`; when no snapshot exists: `ERR EMPTY`.

IDs are 1..16 characters, names 1..32; each token may contain ASCII letters,
digits, `_`, `-`, and names may also contain `.`. Integer fields accept an
optional leading minus in the tokenizer, then range validation is applied.

## Errors

Every error is printed on stdout and leaves state unchanged:
`ERR SYNTAX`, `ERR RANGE`, `ERR DUP`, `ERR NOTFOUND`, `ERR FULL`, `ERR EMPTY`,
`ERR UNKNOWN`. No invalid input may crash the process.
