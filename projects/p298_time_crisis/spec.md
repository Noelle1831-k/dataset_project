# Time Crisis — Tactical Simulation Protocol v1

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits with code 0.
Every invalid token, argument or state transition prints exactly one line `ERR <CODE>` and keeps the
process alive. Integers are signed decimals; all arithmetic is exact integer arithmetic.

## State

Agent: `hp`, `max_hp`, `ammo`, `ammo_cap`, `armor`, `weapon`, `cover` (0/1), `tick`, `score`,
`kills`, `shots`, `status` (ACTIVE/DOWN). Enemies keep spawn order and are never removed; a killed
enemy stays in the table with `state=DEAD`.

Weapons: `PISTOL` power 20 cost 1 reward 60; `RIFLE` power 35 cost 2 reward 90;
`SHOTGUN` power 60 cost 3 reward 140.
Enemy types: `GRUNT` weak +5 reward 100; `HEAVY` weak +0 reward 250;
`SNIPER` weak +8 reward 300; `BOSS` weak +0 reward 1000.

Bounds: hp 1..1000, ammo 1..999, armor 0..500, enemy hp 1..9999, threat 0..999,
step ticks 1..50, rank k 1..64, at most 64 live enemy slots.

## Commands

- `INIT <hp> <ammo> <armor> <weapon>` — start a mission; resets tick, score, kills, shots and
  clears the enemy table and the undo stack.
- `SPAWN <id> <type> <hp> <threat>` — add an enemy; ids are unique, 1..8 alphanumerics/underscore.
- `ENGAGE <id>` — fire the equipped weapon: subtract its ammo cost, add `power + weak` damage,
  add `damage // 5` score, and on a kill add the type reward. Requires ACTIVE agent, live target,
  enough ammo.
- `COVER <ON|OFF|TOGGLE>` — enter or leave cover stance.
- `DESPAWN <id>` — remove an enemy slot entirely (frees capacity).
- `STEP <n>` — advance `n` ticks. Each tick: in cover regain 1 ammo (capped), take
  `sum(threat)` damage reduced by 40% in cover (`t * 6 // 10`), armor absorbs first, agent hp
  floors at 0 and the mission status becomes DOWN (advance stops).
- `UNDO` — restore the snapshot taken before the most recent mutating command.
- `LIST [ALIVE|DEAD|TYPE <t>|HP <min> <max>]` — filtered listing, spawn order preserved.
- `QUERY <id>` — detailed single-enemy record.
- `RANK <k>` — live enemies sorted by threat desc, hp asc, id asc; k clamped to live count.
- `STATS` — aggregate report including integer mean/median hp and kill basis points.

## Output

`OK <CMD> k=v ...`, listings start with `OK LIST count=<n>` then `E ...` rows, ranking starts
with `OK RANK count=<n>` then `R <pos> ...` rows. Error codes: `NO_INIT`, `UNKNOWN_CMD`,
`ARG_COUNT`, `ARG_TYPE`, `ARG_RANGE`, `BAD_ID`, `DUP_ID`, `CAPACITY`, `NO_TARGET`, `DEAD_TARGET`,
`NO_AMMO`, `AGENT_DOWN`, `BAD_STANCE`, `NO_HISTORY`.
