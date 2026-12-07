# Fast Lane Fury -- CLI Racing Engine

Deterministic stdin->stdout line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
Every malformed request prints `ERR <CODE>` on stdout and never aborts the loop.

## Entity model
Car: `id` (1..16 ASCII alnum/underscore), `name` (1..20 ASCII alnum/underscore),
`speed` (50..400), `grip` (10..100), `reliability` (1..100).
Result: `track`, `carId`, integer `totalMs`, monotone `seq`.

## Track derivation (pure integer, code uppercased first)
`h = fold(h*31 + ord(ch)) mod 1000003`, starting at 0.
`laps = 2 + h % 3`, `lengthM = 2000 + ((h//3) % 6)*500`,
`turns = 4 + (h//7) % 5`, `surfaceBp = 900 + (h//11) % 101`.

## Race time (milliseconds, all floor division on non-negative values)
`straightMs = (lengthM * 3600) // speed`
`turnMs = (turns * 12000) // grip`
`lapMs = ((straightMs + turnMs) * surfaceBp) // 1000`
`carHash = fold(...)` over the car id; `risk = (h * 7 + carHash) % 100`
if `risk >= reliability` then `penaltyMs = 1500 + (risk % 7) * 250` else `0`
`totalMs = lapMs * laps + penaltyMs`

## Commands
* `ADD <id> <name> <speed> <grip> <reliability>` -> `OK ADD <id>`
* `UPD <id> <speed|grip|reliability> <value>` -> `OK UPD <id> <field> <value>`
* `DEL <id>` -> `OK DEL <id>`
* `RACE <track> <carId>` -> `OK RACE <TRACK> <carId> <totalMs>`
* `UNDO` -> `OK UNDO` ; empty stack -> `ERR EMPTY`
* `RANK <track> [k]` -> `RANK <TRACK> <shown>` then `<pos> <carId> <totalMs>` lines
* `STATS` -> one line `STATS cars=<n> races=<n> best=<ms> worst=<ms> mean=<ms> median=<ms>`
  (with `races=0` the four numeric slots become `-`)
* `LIST [minSpeed]` -> `LIST <count>` then `<id> <name> <speed> <grip> <reliability>` lines, id-sorted

## Error codes
`ERR INVALID_CMD`, `ERR ARGS`, `ERR DUP_ID`, `ERR NOT_FOUND`, `ERR RANGE`,
`ERR BAD_FIELD`, `ERR EMPTY`, `ERR FULL`.

Caps: 200 cars, 5000 results, history depth 64, rank k in 1..100 (default 10).
Ties break on ascending car id, then ascending seq. Deterministic, no clock, no RNG.
