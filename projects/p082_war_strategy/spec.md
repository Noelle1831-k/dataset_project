# War Strategy+ CLI Specification

Pure stdin -> stdout line protocol. Blank lines ignored, EOF/QUIT exit 0.
Every malformed or illegal request prints `ERR <CODE>` and keeps state unchanged.

## State
- Territories `1..n` (n <= 64). Each has owner (0 neutral, 1 player), garrison, level (0..3), value.
- Territory 1 starts player-owned with garrison 20 and value 30. Others are neutral, value `10 + (7*i) % 20`.
- Adjacency is a ring: |a-b| == 1, plus (1,n) when n > 2.
- History keeps the last 64 full state snapshots.

## Commands
- `INIT <n> <gold>` — reset world; gold in 0..1000000.
- `RECRUIT <tid> <units>` — cost 5 gold per unit, adds to own garrison.
- `DEVELOP <tid>` — cost `(level+1)*40` gold, level+1 and value+10, max level 3.
- `MOVE <src> <dst> <units>` — both player-owned and adjacent, transfers garrison.
- `ATTACK <src> <dst> <units>` — src owned, dst neutral and adjacent.
  attack power `units*3`, defence `garrison*2 + 10`.
  Win: survivors `units - ceil(defence/3)`, dst captured (owner 1).
  Lose: lose all sent units, enemy garrison reduced by `floor(units*3/2)`, floored at 0.
- `UNDO` — restore the snapshot before the last successful mutation, print its command name.
- `STEP` — turn+1, gold += sum of owned values, each neutral garrison += 2.
- `STATE <tid>` — `STATE <tid> <owner> <garrison> <level> <value>`
- `QUERY <owner>` — per territory `T <tid> <owner> <garrison> <level> <value>`, then `COUNT <k>`.
- `RANK <k>` — score `value*2 + garrison + level*15`, order score desc then tid asc,
  lines `RANK <pos> <tid> <score>`.
- `STATS` — `STATS owned=<a> neutral=<b> garrison=<c> gold=<d> value=<e> income=<f> turn=<g>`
- `SCORE` — `owned*100 + ownedGarrison*3 + ownedLevels*20 + gold/2`

## Error codes
NO_INIT, BAD_ARGC, BAD_INT, BAD_COMMAND, BAD_TERRITORY, BAD_UNITS, BAD_OWNER,
BAD_K, NOT_OWNED, NOT_ADJACENT, INSUFFICIENT_GOLD, INSUFFICIENT_UNITS,
MAX_LEVEL, ALREADY_OWNED, NOTHING_TO_UNDO.
