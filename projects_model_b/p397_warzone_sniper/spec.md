# Warzone Sniper - Model B CLI Specification

## Session protocol
One command per line on stdin. Blank lines are ignored. `EXIT` or `QUIT` ends the
process with status 0; end-of-file also exits 0. Invalid input prints one
`ERR <CODE>` line and keeps the session alive.

## Commands
- `INIT [difficulty=1..5] [wind=-50..50] [visibility=1..100] [ammo=1..100] [seed=0..999999]`
  Resets the mission, registry and journal. Defaults are 2, 0, 80, 30, 0.
- `TARGET id=ID distance=100..2500 threat=0..100 priority=1..5 [armor=0..20]`
  Registers a fresh target with `hp=80+armor*15`.
- `ENGAGE id=ID aim=0..100` fires one deterministic shot. Accuracy is derived
  from aim, range, wind, visibility and difficulty; a seeded integer dispersion
  decides hit/headshot. Each shot consumes ammunition; misses raise exposure.
- `UNDO` restores the most recent successful state-changing command.
- `FILTER [status=ACTIVE|ELIMINATED] [min_threat=N] [max_distance=N]
  [sort=ID|DISTANCE|THREAT|PRIORITY|SCORE] [order=ASC|DESC] [limit=1..128]`
  Emits matching target rows, then `FILTER matched=M shown=S`.
- `REPORT` emits mission counters and integer hit accuracy in basis points.
- `STATS` emits integer distance/threat rollups over all registered targets.

## Integer parity
All arithmetic is signed 64-bit integer arithmetic. Division is floor division
for non-negative operands only. The shot dispersion is a fixed arithmetic hash,
not a runtime random number generator.

## Deterministic shot model
`accuracy = clamp(6000 + aim*35 - max(0,distance-300)*2 - abs(wind)*40
 - (100-visibility)*20 - difficulty*100, 50, 9900)`.
`checksum = sum((index+1)*ASCII(id[index]))`.
`roll = (seed*1103515245 + mission_shots*12345 + checksum*7919 + 65537) % 10000`.
A shot hits when `roll < accuracy`; a headshot also needs `roll*5 < accuracy`.
Damage is `15 + accuracy//150 + priority*2`, plus 40 for a headshot.
