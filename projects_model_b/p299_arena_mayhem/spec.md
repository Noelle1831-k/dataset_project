# Arena Mayhem - deterministic combat engine

The engine consumes whitespace-separated `COMMAND key=value ...` lines from
stdin. Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminates with status 0.
Every malformed command prints one `ERR <CODE>` line and leaves the arena
unchanged. Successful mutations return one `OK ...` line.

## State

Players have a stable integer id, ASCII name, team (`red`/`blue`), weapon,
maximum hit points, hit points, attack, armor, status, score, kills, and
credits. Weapon templates are: rifle (100 hp, 18 atk, 6 armor, 60 credits),
shotgun (90 hp, 24 atk, 4 armor, 55 credits), sniper (80 hp, 30 atk, 2 armor,
50 credits). At most 48 players exist.

## Commands

- `REGISTER id=<1..999> name=<1..16 ascii> team=<red|blue> weapon=<rifle|shotgun|sniper>`
  adds a player. Duplicate ids or names fail.
- `ACT id=<id> action=fire target=<id>` deals `max(1, atk - target armor)`.
  The attacker gains `damage * 10` score and `damage * 2` credits; a takedown
  adds 300 score, one kill and 40 credits. A downed target has 0 hp.
- `ACT id=<id> action=heal amount=<1..30>` restores up to maximum hp.
- `ACT id=<id> action=guard amount=<1..10>` raises armor, capped at 40.
- `UPGRADE id=<id> stat=<atk|armor> amount=<1..10>` costs `amount * 12`
  credits. Attack caps at 60 and armor at 40.
- `ROLLBACK steps=<1..20>` restores the arena snapshot before the last N
  successful mutations and discards those journal frames.
- `FILTER [team=] [weapon=] [status=] [min_score=] [max_score=] [sort=score|id|name] [limit=]`
  emits a count and canonical player rows. Score order is score desc, kills
  desc, id asc.
- `LEADERBOARD [k=<1..20>] [team=]` emits the top ranked players.
- `REPORT` emits integer totals, averages, lower median, p25/p75, extrema,
  outlier count and team counts.

All arithmetic is non-negative integer arithmetic. `EXIT` prints nothing.
