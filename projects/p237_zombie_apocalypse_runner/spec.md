# Zombie Apocalypse Runner — CLI engine

Deterministic, integer-only, turn/tick simulation. Reads lines from stdin, writes one
result line (or `ERR <CODE>`) to stdout. Blank lines are ignored; `QUIT` or EOF exits 0.
All numbers are non-negative integers. Every invalid input prints `ERR <CODE>` with exit 0.

## World
- Zones `0..23`; `MAX_SURVIVORS = 64`; undo snapshots kept for the last 32 mutations.
- Initial zone threat: `threat[z] = (z * 3) % 7 + 2`, tick starts at 0.
- Characters (`hp, stam, atk, def`):
  - `RUNNER` 80 / 120 / 6 / 2 — cheaper movement
  - `SNIPER` 70 / 90 / 12 / 1
  - `TANK` 140 / 70 / 5 / 5
  - `SCOUT` 60 / 110 / 7 / 3 — doubled scavenge yield

## Commands
- `INIT <id> <char> <zone>` -> `OK <id> <zone> <hp> <stam>` (errors: ARG, CHAR, ZONE, DUP, CAP)
- `MOVE <id> <zone>` -> `MOVE <id> <zone> <stam> <hp> <supply>`
  - `dz = |zone-zone|`, `dz > 3` -> ERR RANGE; cost `dz*4+8`, RUNNER `dz*3+5`, `dz==0` costs 2.
  - insufficient stamina -> ERR STAM. Supply found `(zone*7+tick*3)%9+1`.
  - arrival damage `(threat-def)//3` when `threat > def+3`.
- `ACT <id> ATTACK|EVADE|SCAVENGE|REST` -> `ACT <id> <action> <score> <hp> <supply> <threat>`
  - ATTACK: 10 stamina, power `atk + supply//10 + tick%3`; win -> score `threat*8+20`,
    supply +4, threat halved; lose -> `hp -= threat-power`, score +4, threat +2.
  - EVADE: 12 stamina, threat halved, score +3 (+2 for RUNNER).
  - SCAVENGE: 6 stamina, gain `(zone*11+tick*7)%13+2` (SCOUT doubles), score +1.
  - REST: stamina +15 capped; consumes 1 supply for +2 hp.
  - errors: ACT (unknown action), STAM, DEAD, NOID
- `STEP` -> `TICK <tick> <alive> <total_score>`: tick++, alive survivors +6 stamina,
  `threat[zone] += tick%4+1`, damage `(threat-def)//4`, supply `-= supply//20`.
- `UNDO` -> `UNDO <tick> <depth>` restores the previous snapshot, else ERR NOUNDO.
- `EXTRACT <id>` -> `EXTRACT <id> <score> <escaped>` removes an ALIVE survivor.
- `STATE <id>` -> `STATE <id> <char> <zone> <hp> <maxhp> <stam> <maxstam> <supply> <score> <status>`
- `QUERY <zone> <min_score>` -> `QUERY <n>` then `Q <id> <zone> <hp> <score>` rows,
  sorted score desc, then id asc.
- `RANK <k>` -> `RANK <n>` then `R <pos> <id> <score> <hp> <zone>`,
  sorted score desc, hp desc, id asc; k clamped to `1..count`.
- `STATS` -> `STATS <count> <alive> <down> <total_score> <avg> <median> <top_zone> <escaped>`;
  avg is floor division, median is the lower middle for even counts, top_zone ties -> smallest.
- Unknown command -> ERR CMD; wrong arity -> ERR ARG.
