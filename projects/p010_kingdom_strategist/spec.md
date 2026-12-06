# Kingdom Strategist — deterministic CLI specification

Pure stdin -> stdout line protocol. Blank lines are ignored; `QUIT` or EOF exits 0.
All arithmetic is integer and non-negative. Errors print `ERR <CODE>` and never change state.

## Commands
- `INIT <gold> <food> <wood> <stone>` — 4 integers in `[0,1000000]`. Resets the world (tick 0, history cleared) and seeds 5 AI kingdoms k1..k5.
- `BUILD <type> <count>` — type in farm/barracks/market/quarry/wall, count in `[1,100]`.
- `TRAIN <unit> <count>` — unit in infantry/archer/cavalry/siege, count in `[1,500]`.
- `TURN <n>` — advance 1..50 ticks of production, upkeep and AI growth.
- `MARCH <target> <unit> <count>` — attack k1..k5 with count troops of one unit type.
- `UNDO` — restore the snapshot before the last successful BUILD/TRAIN/TURN/MARCH (max 64).
- `RANK` — 6 lines `RANK <pos> <id> <score> <army> <lands> <gold>`, then `END`.
- `STATS` — `STATS ARMY ...` and `STATS SCORE ...` lines, then `END`.

Commands other than INIT/QUIT before INIT yield `ERR STATE`.

## Costs and power
Units (atk, gold/food/wood/stone):
infantry 3, 2/1/0/0; archer 4, 3/1/1/0; cavalry 6, 5/3/0/0; siege 9, 8/0/4/2.
Buildings (wood/stone unless noted): farm 10/5, barracks 15/10, market 20 wood + 10 gold, quarry 12/8, wall 5/20.
Building score weights: farm 4, barracks 6, market 5, quarry 4, wall 8.
Army capacity = `50 + barracks*20`; army is capped at 50..1000. Building total cap 150.

## Tick
Per tick: gold `+= 3 + market*8`; food `+= 5 + farm*6`; wood `+= 2 + lands*3`; stone `+= 1 + quarry*4`.
Upkeep `= (army_total + 9)//10`. If food >= upkeep subtract it, else food=0 and every unit loses 5% (`x -= x//20`).
Each non-vassal AI grows: gold `+= 2 + index`, infantry `+= 1`. Then tick += 1.

## Battle
Attacker power `= count * atk * terrain_mod // 10000`, with terrain (plains/hills/forest) modifiers:
inf 10000/11000/10500, arc 10000/10500/11500, cav 10000/8000/7000, siege 10000/7000/6000.
Defender power `= army_points * (10000 + wall*400) // 10000`.
Both sides lose `own * enemy_power // (a_power + d_power)` per committed element.
If `a_power >= d_power`: WIN, player lands += target lands, target becomes a vassal with lands 0 and half score, loot half of each target resource.
Otherwise LOSE. Vassal targets are invalid (`ERR TARGET`).

## Ranking and stats
Score = army points + building points + resources//10 + lands*50; vassals score//=2.
Sort by score descending then id ascending. Stats are over all 6 kingdoms; median is `(scores[2]+scores[3])//2`.
