# Battlefield Commander CLI Specification

A deterministic, integer-only turn game over nine sectors. Each sector has fixed terrain:
`PLAIN, FOREST, HILL, PLAIN, RIVER, HILL, FOREST, PLAIN, RIDGE`.
Unit kinds are `INF`, `CAV`, `ARC`. Terrain factors are integer percentages:
PLAIN (INF 100, CAV 120, ARC 90), FOREST (110, 70, 80), HILL (90, 80, 120),
RIVER (80, 60, 100), RIDGE (100, 70, 110).

## Commands

* `INIT gold supply morale` — reset all state; ranges 0..1000000, 0..1000000, 0..100.
* `RECRUIT id kind attack defense troops sector` — create a unit. ID is lowercase
  `[a-z][a-z0-9_]{0,15}`, attack/defense 1..100, troops 1..10000, sector 0..8.
  Gold cost is `50 + attack*4 + defense*3 + troops//10`; supply cost is
  `20 + troops//20`. A successful command advances the turn.
* `MOVE id sector` — relocate a unit; supply cost is
  `abs(new-old) * (1 + troops//500)`. A successful relocation advances the turn.
* `ENGAGE sector enemy_power` — fight all active units in the sector.
  Per-unit power is `troops*(attack*2+defense)*terrain_factor//1000`.
  Army power is `sum(unit power)*(50+morale)//100`. Victory uses `>=`.
  Victory losses are `enemy_power*100//(army_power+100)`, rewards are
  `enemy_power//3+10` gold and `enemy_power//5+5` supply, morale gains 6 (cap 100).
  Defeat losses are `troops*(enemy_power-army_power+enemy_power)//(enemy_power*4+1)`,
  capped at sector troops, and morale loses 8 (floor 0). Losses are allocated
  proportionally by troops with the sorted-ID remainder rule.
* `UNDO [count]` — restore up to count (default 1) snapshots; output applied count.
* `QUERY unit id` / `QUERY sector n` / `QUERY kind kind` / `QUERY list`.
* `STATS` — resources, counts, battle record, average attack, lower median defense,
  strongest active unit.
* `TOP k` — active units by power descending, then ID ascending.

Blank lines are ignored. `QUIT` or EOF exits 0. Every malformed command prints
`ERR <CODE>` and leaves state unchanged. Codes: `E_ARGS`, `E_CMD`, `E_STATE`,
`E_DUP`, `E_NOID`, `E_INACTIVE`, `E_GOLD`, `E_SUPPLY`, `E_NOARMY`, `E_NOHISTORY`.
