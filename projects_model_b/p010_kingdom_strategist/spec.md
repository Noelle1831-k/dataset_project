# Kingdom Strategist (Model B)

Line-oriented deterministic strategy engine. Every command is a single line of
uppercase command token followed by `key=value` arguments. Blank lines are
ignored. `EXIT`, `QUIT`, or EOF terminates successfully. All errors print
`ERR <CODE>` and processing continues.

## Commands
- `FOUND id=<id> name=<name> terrain=<PLAINS|FOREST|HILLS|COAST> grain=<n> gold=<n> troops=<n>`
  Creates an ACTIVE kingdom with farm/mine/barracks/walls level 1, morale 60.
  Resources and troops must be non-negative, troops positive, id unique.
- `DEVELOP id=<id> sector=<farm|mine|barracks|walls> amount=<1..10>`
  Costs 25 gold and 10 grain per level, then raises the chosen level.
- `RECRUIT id=<id> amount=<1..50>` costs 12 gold and 6 grain per soldier.
- `MARCH attacker=<id> defender=<id> troops=<1..available>`
  Compares integer power: troops*(morale+barracks*6+terrain-attack*10) versus
  defender.troops*(morale+walls*8+terrain-defense*10). Ties defend.
- `STATUS id=<id>` prints canonical kingdom state and score.
- `REPORT [sort=score|troops|id] [limit=1..50]` ranks ACTIVE kingdoms.
- `ROLLBACK steps=<1..history>` restores the snapshot before those mutations.
- `EXIT` / `QUIT` ends the stream with exit code 0.

Score = grain//10 + gold//5 + troops*2 + levels*15 + wins*40 - losses*15 +
morale//2. Sorting is descending score/troops then ascending id.
