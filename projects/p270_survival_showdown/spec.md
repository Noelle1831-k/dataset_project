# Survival Showdown — CLI Spec

Turn-based arena survival simulation. One command per stdin line; output per command on stdout.
Blank lines ignored. `QUIT` or EOF exits 0. All errors print `ERR <CODE>` and never mutate state.

## State
tick, arena radius, init radius, shrink_interval, shrink_amount, hp, max_hp, ammo (cap 30),
score, kills, best_combo, combo, shots, hits, and enemy list (max 200).

Enemy: id, kind, hp, bounty, dist, speed.
Kinds: GRUNT(bite 3), SWARM(bite 1), BRUTE(bite 8), ELITE(bite 5).

Weapons: PISTOL(dmg 7, cost 1, range 4), RIFLE(dmg 16, cost 2, range 9),
CANNON(dmg 34, cost 4, range 14). Combo adds `combo * 2` bonus damage.

## Commands
- `INIT <radius> <shrink_interval> <shrink_amount> <player_hp>` — radius 1..100000,
  interval 1..1000, amount 1..1000, hp 1..100000. Resets world, clears history,
  ammo=10, score=0, tick=0. Output `OK INIT radius=<r>`.
- `SPAWN <id> <KIND> <hp> <bounty> <dist> <speed>` — id len 1..16, alnum/`_`/`-`;
  hp 1..10000; bounty 0..100000; dist 1..arena; speed 1..10; unique id; cap 200.
  Output `OK SPAWN <id>`.
- `ATTACK <id> <WEAPON>` — needs ammo >= cost and dist <= weapon range.
  Applies damage; on kill score += bounty*(10+combo)//10, kills+1, combo+1 (cap 10),
  best_combo updated, enemy removed. A non-lethal hit resets combo to 0.
  Output `HIT <id> hp=<left> combo=<c>` or `KILL <id> score=<total> combo=<c>`.
- `TICK <n>` (1..1000) — repeat n times: tick+1; ammo=min(30, ammo+3); every enemy
  dist=max(0, dist-speed); enemies at dist 0 bite for kind damage (ordered by id);
  on interval boundary arena=max(1, arena-amount) then remove enemies with dist > arena
  as swept. If hp <= 0 -> hp=0 and `DIED tick=<t> score=<s> kills=<k>`.
  Otherwise after the loop prints `TICK tick=<t> arena=<a> hp=<h> ammo=<m> swept=<s> score=<sc>`.
- `UNDO` — restores the snapshot before the last successful INIT-free mutation
  (SPAWN/ATTACK/TICK), depth 64. Empty -> ERR NO_UNDO. Output `UNDO ok tick=<t> enemies=<n> hp=<h>`.
- `LIST <KIND|ALL> <limit>` — limit 0..1000 (0 = all). Sort by bounty desc, hp desc, id asc.
  Prints `LIST count=<printed>` then `ENEMY id=<id> kind=<k> hp=<h> bounty=<b> dist=<d> speed=<s>`.
- `STATS` — `STATS tick=<t> arena=<a> enemies=<n> alive=<0|1> hp=<h> ammo=<m> score=<s>
  kills=<k> best_combo=<b> total_hp=<h> total_bounty=<b> mean_hp=<m> median_hp=<m>
  top=<id1,id2,id3|->`. Mean/median integer floor; median of even count uses lower middle.
- `QUIT` — exit.

## Error codes
NO_INIT, INIT, ARGS, KIND, DUP_ID, CAP, RANGE, NO_TARGET, WEAPON, AMMO,
OUT_OF_RANGE, DEAD, NO_UNDO, LIMIT, TICK, CMD.
