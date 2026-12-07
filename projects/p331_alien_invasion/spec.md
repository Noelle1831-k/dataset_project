# Alien Invasion CLI Specification

Pure stdin to stdout. Blank lines are ignored. `QUIT` or EOF exits with status 0.
Unknown commands and invalid arguments print one `ERR <CODE>` line and never crash.

## State
The defense starts only after `INIT`. Base integrity is 100. Energy, ammo and the
active-alien capacity come from INIT. Each alien has an id, lane, distance, hp,
threat and speed. Speed is `min(5, 1 + threat // 20)`. All arithmetic is integer.

## Commands
- `INIT <energy> <ammo> <capacity>`: energy/ammo 0..10000, capacity 1..50.
  Success: `OK INIT base=100 energy=<e> ammo=<a> capacity=<c>`. History clears.
- `DEPLOY <id> <lane> <distance> <hp> <threat>`: id is 1..16 chars of ASCII
  letters/digits/underscore. lane 0..7, distance 1..100, hp 1..500, threat 1..100.
  Success: `OK DEPLOY <id> <active_count>`.
- `FIRE <id> <power>`: power 1..1000, requires ammo and energy. Consumes one ammo
  and `power` energy. If power >= hp the alien dies and score increases by
  `threat * 10 + (100 - distance)`. Success: `OK FIRE <id> HIT <hp_left>` or
  `OK FIRE <id> KILL <score_gain>`.
- `ADVANCE <ticks>`: ticks 1..10. Every tick each alien moves `speed` closer.
  Aliens at distance <= 0 breach: base loses their threat and they are removed.
  Success: `OK ADVANCE breaches=<this command's breaches> active=<n> base=<v>`.
- `UNDO`: restore the state before the most recent successful DEPLOY/FIRE/ADVANCE.
  At most 32 snapshots are retained. Success: `OK UNDO depth=<remaining_snapshots>`.
- `QUERY <mode> ...`: modes `ALL`, `TOP <k>`, `LANE <lane>`, `RANGE <lo> <hi>`,
  `ID <id>`. Every result is zero or more `ALIEN <id> <lane> <dist> <hp> <threat>
  <speed>` lines followed by `END <count>`. ALL/LANE/RANGE order is id ascending.
  TOP orders by threat descending, distance ascending, id ascending.
- `STATS`: `STATS active=<n> kills=<k> breaches=<b> base=<v> energy=<e>
  ammo=<a> score=<s> mean=<m> median=<md>`. Mean is integer floor; median of an
  even count is the floor of the two middle values' average.

## Errors
`NOINIT`, `INIT`, `CMD`, `ARG`, `ID`, `DUP`, `CAP`, `NOID`, `AMMO`, `ENERGY`,
`OVER`, `HIST`, `RANGE`. Mutating commands fail with OVER after base reaches 0;
UNDO remains available to roll back a defeat. Invalid commands in an uninitialized
session report NOINIT before parsing their arguments. No floating point is used.
