# Ninja Duel — Deterministic Duel Engine

## Protocol
One command per line on stdin; blank lines ignored; `EOF`/`EXIT`/`QUIT` stop with code 0.
Tokens are whitespace separated. First token is the command; the rest are `key=value` pairs
(unique keys, no bare tokens). Unknown syntax prints `ERR SYNTAX`; bad types/ranges/missing
keys print `ERR ARG`; all errors exit 0 and processing continues.

## Commands
- `REGISTER id= hp= atk= def= spd= style=`
  - id: 1..16 chars from `[A-Za-z0-9_-]`; hp 1..9999; atk 1..999; def 0..999; spd 0..999;
    style in `blade|shuriken|chain`. Duplicate id -> `ERR DUPLICATE`, capacity 64 -> `ERR LIMIT`.
  - Output `OK REGISTER id=.. hp=.. atk=.. def=.. spd=.. style=..`.
- `DUEL a= b=` — both must exist, differ and be `ready`; otherwise `ERR NOT_FOUND`/`ERR STATE`.
  Output `OK DUEL a=.. b=.. tick=0`. Both become `dueling`.
- `ACT id= move=strike|guard|feint|shuriken` — actor must be dueling.
  - Tick advances first. `guard` sets guard, no damage: `OK ACT id=.. move=guard tick=.. target=..`.
  - Damage: `raw = atk*100 // (100 + def)`; shuriken halves defender def before division.
  - Style ring: blade > chain > shuriken > blade gives `raw = raw*125 // 100`.
  - Guard reduction `raw = raw*70 // 100` unless move is `feint`; feint clears defender guard.
  - Fatigue: tick >= 12 gives `raw = raw*110 // 100`.
  - Move multiplier: strike 100, shuriken 90 (shuriken style only, else `ERR MOVE`), feint 50.
  - Final damage floor 1; hp clamps at 0. Output `HIT id= target= dmg= hp= tick=`.
  - `ALERT heavy_hit id= target= dmg=` when dmg >= 150; `ALERT low_hp id= hp= pct=` when
    `0 < hp` and `hp*100 // max_hp <= 20`.
  - Knockout: defender `defeated`, attacker `ready` and wins+1, duel closes:
    `WINNER id= loser= rounds=..` (rounds = tick).
- `ROLLBACK n=` — restore n prior snapshots (journal keeps last 100). n<=0 -> `ERR ARG`;
  n>depth -> `ERR LIMIT`. Output `OK ROLLBACK n=.. seq=..`.
- `FILTER [style= status= min_hp= max_hp= min_atk= sort=id|hp|atk|def|spd|wins|score
  order=asc|desc top=]` — default sort id asc, top 0 = all.
  `FILTER count= shown=` then `MATCH id= hp= atk= def= spd= style= status= wins= score=`.
- `LEADERBOARD [metric=score|wins|hp top=]` — default score/3; ties by id asc.
  `BOARD metric= count=`, then `RANK pos= id= value=`.
- `REPORT [style=]` — `REPORT count= mean_hp= median_hp= p90_hp= max_hp= min_hp= total_wins=`.
  Mean floor; median average of two middle values floored; p90 index `n*9//10`.

`score = atk*3 + def*2 + spd*2 + hp//10 + wins*50` using current hp; all arithmetic is
non-negative integer floor division.
