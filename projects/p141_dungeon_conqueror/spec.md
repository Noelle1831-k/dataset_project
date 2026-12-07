# Dungeon Conqueror CLI Contract

The engine reads one command per line from stdin, ignores blank lines, and exits 0 on
`QUIT` or end of input. Errors print exactly one `ERR <CODE>` line and never abort the
session. All coordinates are zero-based and all arithmetic is integer arithmetic.

## Commands

- `INIT <W> <H> <HP> <ATK>` reset the dungeon, hero position `(0,0)`, turn 0, gold
  0, kills 0, and clear history. `1 <= W,H <= 50`, `1 <= HP <= 10000`, `1 <= ATK <= 1000`.
- `ADD <ID> <M|T> <X> <Y> <HP> <ATK> <GOLD>` create a monster or treasure. IDs are
  unique ASCII alphanumeric/underscore tokens of at most 16 characters. Monsters need
  positive HP and ATK; treasures need zero HP/ATK and positive GOLD. Maximum live entities
  is 128.
- `MOVE <U|D|L|R>` move one tile, clamped at dungeon borders. Entering a treasure tile
  collects every live treasure there and adds its gold. One turn passes.
- `ATTACK <ID>` attack a live monster on the same or an adjacent tile (Manhattan distance
  at most 1). The hero deals `ATK`, then the surviving monster retaliates. Loot is granted
  only on a kill. One turn passes.
- `UNDO [N]` roll back the last `N` state-changing actions (default 1); `1 <= N <= 1000`.
- `QUERY <ALL|MONSTERS|TREASURES|ID <ID>|RANGE <X1> <Y1> <X2> <Y2>|RANK <K>>`
  list live entities in ID order, look up one entity, scan an inclusive rectangle, or
  show the top K monsters by threat `HP * ATK + GOLD` (score descending, ID ascending).
- `STATS` print the turn/hero state followed by aggregate dungeon statistics.

Query and ranking responses end with `END <count>`. Entity lines use
`ENTITY <ID> <TYPE> <X> <Y> <HP> <ATK> <GOLD>`; rank lines use
`RANK <POSITION> <ID> <SCORE>`.
