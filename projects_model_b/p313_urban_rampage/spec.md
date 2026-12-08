# Urban Rampage - Model B CLI Specification

Deterministic stdin -> stdout campaign simulator. One command per line; blank
lines are ignored; `EXIT`, `QUIT` or EOF terminate with exit code 0.

## Commands

| Command | Syntax | Effect |
|---|---|---|
| INIT | `INIT districts=<2..12> budget=<0..9999>` | Create the campaign once. |
| RECRUIT | `RECRUIT id=<token> skill=<1..10> stealth=<1..10>` | Add a vigilante, weapon/score/heat start at 0. |
| DEPLOY | `DEPLOY id=<token> district=<1..districts> threat=<1..10>` | Resolve one mission tick. |
| UPGRADE | `UPGRADE id=<token> track=<skill\|stealth\|weapon> points=<1..5>` | Spend budget to raise a track. |
| ROLLBACK | `ROLLBACK steps=<1..64>` | Replay back the last N mutations. |
| LEADERBOARD | `LEADERBOARD k=<1..32> [min_score=<0..>] [max_heat=<0..99>]` | Filter, sort, top-K. |
| REPORT | `REPORT [id=<token>]` | Single vigilante detail or campaign rollup. |

`EXIT` / `QUIT` print `BYE` and stop. All errors print one `ERR ...` line and
keep exit code 0.

## Deployment arithmetic (exact integers)

`eff = skill*3 + stealth*2 + weapon*5`, `margin = eff - threat*4`.

* `margin > 0` -> `WIN`: score += 5 + margin*2 (+4 when threat >= 7);
  captures += 1; budget += 12 + threat*2; heat += threat*2.
* `margin == 0` -> `HOLD`: score += threat; budget += 4; heat += threat*2.
* `margin < 0` -> `LOSS`: score -= min(-margin, score); budget -= min(budget, threat);
  heat += threat*3.

Deployments increment the turn. Heat is capped at 99. A vigilante with heat
>= 60 is in `LOCKDOWN` and further deployments answer `ERR ALERT`. Heat >= 40
reports `alert=HIGH`. Score is clamped at 0 (never negative).

Upgrade costs per point: skill 9, stealth 7, weapon 12. Caps: skill/stealth 10,
weapon 5. Insufficient budget -> `ERR BUDGET`.

Leaderboard order: score desc, captures desc, skill desc, stealth desc, id asc.
`k` never exceeds the number of matches.

## Status codes

`ERR SYNTAX`, `ERR ARG <field>`, `ERR RANGE <field>`, `ERR NOTFOUND <id>`,
`ERR DUPLICATE <id>`, `ERR STATE`, `ERR BUDGET need=<n> have=<n>`,
`ERR LIMIT <field>`, `ERR ALERT <id>`, `ERR EMPTY`, `ERR UNKNOWN <cmd>`.

## Output shapes

```
OK INIT districts=6 budget=120 turn=0
OK RECRUIT id=v1 skill=7 stealth=5 weapon=0 score=0 heat=0
OK DEPLOY id=v1 outcome=WIN district=2 threat=4 gained=21 score=21 heat=8 budget=152 alert=LOW
OK UPGRADE id=v1 track=weapon value=1 cost=12 budget=140
OK ROLLBACK steps=1 restored=0 turn=3
OK LEADERBOARD count=2
RANK i=1 id=v1 score=21 captures=1 heat=8
OK REPORT vigilantes=2 score=<sum> captures=<sum> heat=<sum> budget=<n> mean=<n> median=<n> p90=<n> outliers=<n>
OK REPORT id=v1 skill=7 stealth=5 weapon=1 score=21 captures=1 heat=8 deployments=1 status=CLEAR
BYE vigilantes=2 turn=3
```

Metrics use non-negative integer division with explicit remainder rounding
(`mean` floored, `median` lower-middle, `p90` via index `(9*n)//10`).
