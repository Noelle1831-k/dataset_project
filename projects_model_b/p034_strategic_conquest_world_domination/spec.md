# Strategic Conquest: World Domination (Model-B)

Deterministic stdin -> stdout turn-based conquest engine. One command per line;
blank lines are ignored; `EXIT`/`QUIT`/EOF ends the process with status 0.

## World

Twelve fixed territories (T1..T12) with fixed terrain, resource value, garrison
and initial owner (`PLAYER`, `ENEMY`, `NEUTRAL`). The player starts with gold 40,
one turn counter at 0, and owns T1..T3. Terrain defense is an integer percent:
PLAINS 100, HILLS 120, FOREST 110, DESERT 90, MOUNTAIN 140.

## Commands

* `INIT name=<faction>` - build the world once.
* `RECRUIT troops=<n>` - spend 2 gold per troop in capital T1 (capacity = resource*5+10).
* `MARCH from=<id> to=<id> troops=<n>` - reinforce an owned target (`result=MOVE`) or
  resolve one integer battle (`result=WIN`/`result=LOSS`).
* `FORTIFY territory=<id> points=<n>` - 3 gold per point, fortification capped at 10.
* `TICK turns=<k>` - k in 1..20; income = owned resource * 2, garrisons grow by 1 up to capacity.
* `ROLLBACK steps=<k>` - restore the snapshot taken k state-changing commands ago.
* `INSPECT territory=<id>` / `FILTER terrain=<t> [owner=<o>]` /
  `LEADERBOARD k=<n>` / `REPORT` - read-only views.
* Any invalid line prints `ERR <CODE>` and never changes state.

Battle: defense power = troops*def_pct//100 + fort*25; attack power = committed*100.
Attack wins when attack >= defense. Winner losses = defense//100 (leaving >= 1
occupier); loser defender losses = attack//300. All arithmetic is exact integer
and language-independent.
