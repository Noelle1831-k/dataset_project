# Battlefield Commander (Model B)

Pure stdin/stdout line protocol. Blank lines are ignored; `EXIT`, `QUIT`, or EOF terminate with code 0.
All numbers are exact integers. Mutating commands are journaled before they run.

## Commands
- `INIT terrain=<plains|forest|hills|desert> supplies=<0..1000> morale=<0..100>`
  Resets the world and journal. Output: `OK INIT terrain=T supplies=S morale=M`
- `REGISTER id=<lowercase id,s> type=<infantry|cavalry|artillery> strength=<1..1000> sector=<1..9> stance=<assault|defend|flank>`
  Output: `OK REGISTER id=I type=T strength=N sector=K stance=X total=C`
- `UPDATE id=<id> [strength=<1..1000>] [sector=<1..9>] [stance=<...>]`
  At least one editable field. Output: `OK UPDATE id=I strength=N sector=K stance=X total=C`
- `ENGAGE sector=<1..9> enemy=<1..1000>`
  Output: `OK ENGAGE sector=K enemy=E result=<victory|defeat|draw> force=F enemy_power=P casualties=L routed=R supplies=S morale=M battles=B`
- `ROLLBACK steps=<1..50>` Restores the state before the Nth most recent mutation.
  Output: `OK ROLLBACK steps=N depth=D total=C supplies=S morale=M`
- `FILTER [type=<...>] [stance=<...>] [sector=<1..9>] [min_strength=<0..1000>] [max_strength=<0..1000>] [sort=<name|strength|score>] [top=<1..50>]`
  Output: `OK FILTER count=N` then one `SQUAD id=I type=T strength=N sector=K stance=X score=S` per returned squad.
  Sorting is descending for score/strength, ascending id for name; tie-breaks are strength descending then id ascending; last tie id ascending. Default sort=score, no top limit.
- `REPORT` Output: `OK REPORT squads=N sectors=K total_strength=T mean_strength=M median_strength=D min_strength=MIN max_strength=MAX avg_score=A top_id=I top_score=S battles=B wins=W losses=L`
- `EXIT` / `QUIT`

## Rules
Terrain factors: plains=10000, forest=9000, hills=11000, desert=8000.
Stance factors: assault=12000, defend=10000, flank=11500.
Force = (sum over squads in sector of strength*stance_factor)*terrain_factor//100000000 + morale*3 + supplies//20.
Enemy power = enemy*10. Draw only on exact equality. Supply cost = engaged*5 + enemy//100.
Casualty rate (basis points): victory = 1500 + enemy_power*4000//max(force,1); defeat = 5000 + force*3000//enemy_power; draw = 2500.
Each engaged squad loses strength*rate//10000, minimum 1 when strength>0, clamped at its strength. Strength may become 0; routed counts zero-strength engaged squads.
Morale: victory +4, defeat -6, draw 0, clamped 0..100. Global battles/wins/losses and squad counters update together.
Score = max(0, strength*10 + wins*25 - losses*15).

## Errors
Invalid syntax/key/value: `ERR SYNTAX` (line structure) or `ERR ARG` (argument validation).
Unknown command `ERR UNKNOWN`; not initialized `ERR STATE`; duplicate id `ERR DUPLICATE`; missing id `ERR NOT_FOUND`;
no squads in sector `ERR EMPTY`; insufficient supplies `ERR SUPPLIES`; rollback beyond depth `ERR RANGE`.
Every error prints exactly `ERR <CODE>` and exits normally. Failed commands do not mutate state.
