# Laser Defender — deterministic CLI

Input is one command per line. Blank lines are ignored. `EXIT` and `QUIT` terminate with status 0.
All arithmetic is integer. Unknown, malformed, or out-of-range input prints `ERR <CODE> ...` and never crashes.

## Commands
- `INIT <sector> <difficulty>` — reset the arena; difficulty is 1..5.
- `SPAWN <id> <hp> <armor> <lane> <speed>` — add a hostile at distance `12 + lane`; id is unique.
- `FIRE <id> <power> <FOCUS|SPREAD>` — laser damage is `2*laser_level + power + focus_bonus - armor`.
- `SHIELD <RAISE|DEFLECT|RECHARGE> <amount>` — raise barrier energy, gain deflect charges, or trade barrier energy for hull repair (2 energy per hull).
- `TICK <n>` — advance 1..50 ticks. Enemies close in, breach at distance 0, shields absorb damage, deflect charges cancel a breach, barriers regenerate.
- `UNDO <n>` — restore up to n prior snapshots.
- `REPORT <STATE|SCORE|STATS|LANES|LOG>` — deterministic text report.

## Rules
Hull starts at 100, barrier at 0, laser level 1. Kills award score and salvage; every 3 kills improve lasers, every 5 improve barrier regeneration. A breach costs score but never below zero. Enemy order is distance then ASCII id. At hull 0 the run is DOWN and further actions are rejected except REPORT, UNDO, INIT, EXIT.
