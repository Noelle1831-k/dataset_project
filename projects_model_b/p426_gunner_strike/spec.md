# Gunner Strike — deterministic tactical CLI

All input is `stdin`, output is `stdout`. Blank lines are ignored; `EXIT` or `QUIT` exits 0.
Tokens are `COMMAND key=value`; integer fields are strict non-negative decimal integers.

## Commands

- `INIT level=<1..20> hp=<10..500> ammo=<1..999> score=<0..999999>` starts a run (once).
  Spawns 3-5 enemies from the level seed; every fifth level ends with a boss.
- `MOVE dir=<north|south|east|west> [steps=<1..3>]` moves inside the 8x8 arena.
- `ENGAGE target=<id> weapon=<pistol|rifle|cannon>` fires if the target is alive and ammo
  covers the cost. Damage uses the weapon base plus the damage upgrade.
- `UPGRADE ability=<damage|armor|magazine>` spends score; each track has five levels.
- `ROLLBACK` restores the snapshot before the most recent state-changing command.
- `QUERY [filter=<all|alive|dead|elite|boss|grunt>] [sort=<id|hp|bounty>] [limit=<0..20>]`
  emits `ENEMY ...` rows between `OK QUERY` and `END QUERY`.
- `REPORT` emits run counters, enemy rollups, and score metrics.
- `EXIT` (or `QUIT`) prints `BYE` and exits 0.

## Errors

Syntax/value errors print one `ERR <CODE>` line and never crash. Codes are
`SYNTAX`, `TYPE`, `RANGE`, `NOT_INIT`, `ALREADY_INIT`, `NOT_FOUND`, `DEAD`,
`AMMO`, `SCORE`, `EMPTY`, and `COMMAND`.

When a run is active, every state-changing command is journaled first, so
`ROLLBACK` also restores counters and enemy status. Multiple rollbacks pop history
in last-in-first-out order.
