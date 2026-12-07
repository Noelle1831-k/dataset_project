# Ninja Duel — Deterministic Combat Simulation CLI

## Overview
Pure stdin -> stdout line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
Every ninja has: id (string, 1..16 alnum chars), hp (int), stamina (int),
atk (int), stance (one of `wind`, `water`, `fire`, `shadow`), duel (arena id),
and a monotonic `seq` used for tie-breaking.

## Global constants
- MAX_HP = 100, MAX_STAMINA = 60, MAX_NINJAS = 64, DUELS = 8 (ids `d0`..`d7`).

## Commands (all output one line, `ERR <CODE>` on failure, exit stays 0)

### INIT <duel_count>
Creates `n` duels (1..8) and clears all ninjas and history. Output `OK INIT <n>`.
Subsequent INIT resets everything.

### SPAWN <id> <duel> <hp> <stamina> <atk> <stance>
Validates: id not already present, duel exists, 1<=hp<=100, 1<=stamina<=60,
1<=atk<=50, stance in set, ninja count < 64. Output `OK SPAWN <id> <hp> <stamina> <atk> <stance>`.
Errors: `ERR DUP_ID`, `ERR NO_DUEL`, `ERR RANGE`, `ERR STANCE`, `ERR FULL`, `ERR ARGS`.
Every successful mutation first records a full-state journal entry (depth 128, oldest dropped).

### MOVE <id> <dx> <dy>
Moves a ninja within arena grid of size 9x9 (coords 0..8). Cost 3 stamina.
If stamina < 3 -> `ERR STAMINA`. If destination out of bounds -> `ERR BOUNDS`.
Output `OK MOVE <id> <x> <y> <stamina>`.

### STRIKE <id> <target> <power>
Attacker spends `power` stamina (1..20); damage = power * atk // 10 + stance bonus,
where stance bonus is `fire` +3, `wind` +1, `water` +0, `shadow` +2. If same duel and
Chebyshev distance <= 1 the damage is doubled (close quarters). Damage reduces target hp,
floored at 0. Target gains 1 stamina (max 60) when struck. Output
`OK STRIKE <id> <target> <damage> <target_hp>`. Errors: `ERR NO_NINJA`, `ERR STAMINA`,
`ERR SELF`, `ERR DUEL_MISMATCH`, `ERR DOWN` (target or attacker hp 0).

### UNDO
Reverts the last recorded mutation (spawn/move/strike/reset) restoring the previous
full state snapshot including counters. History depth 128. Output `OK UNDO <remaining>`; if empty `ERR UNDO_EMPTY`.

### STATE <id>
Output `STATE <id> <duel> <hp> <stamina> <atk> <stance> <x> <y> <seq>`. `ERR NO_NINJA`.

### TOP <duel> <k>
Rank living ninjas in the duel by score desc, then seq asc. Score =
hp * 100 + stamina * 10 + atk * 5 + stance_score (wind 20, water 10, fire 30, shadow 25).
Output `TOP <duel> <count> <id1>:<score1> ...`. If k <= 0 or no duel -> `ERR ARGS`/`ERR NO_DUEL`.
k is clamped to available living ninjas in that duel.

### STATS
Output `STATS ninjas=<n> alive=<a> hp_sum=<h> stam_sum=<s> atk_sum=<t> duels=<d> history=<hd> strikes=<k> dmg_sum=<ds> avg_hp=<av>`.
`avg_hp` is the integer floor mean of hp over all living and down ninjas (0 when empty).
`strikes` and `dmg_sum` are lifetime counters snapshotted by history, so UNDO restores them too.

### RESET
Clears all ninjas and history but keeps duel count, appends a history snapshot before clearing.
Output `OK RESET`.

## Error recovery
Any error keeps state unchanged (except documented stamina/hp effects only on success).
Unknown command -> `ERR CMD`.
