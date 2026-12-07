# Fantasy Dungeon Delve

A deterministic stdin/stdout simulation of a dungeon builder and a single hero.
All numbers are integers. Blank lines are ignored; QUIT or EOF exits with status 0.

## State

A run starts only after `INIT gold hp capacity`. It owns `gold`, `hp`, `capacity`,
an ordered room registry, a history stack, and a `dead` flag. Rooms are stored in
ascending ASCII identifier order. A room has a unique identifier, depth, threat,
reward and status (`unexplored`, `cleared`, `failed`). History holds at most 1024
actions. Queries and reports are always allowed; mutations fail with `ERR DEAD`
after hp reaches zero.

## Commands

- `INIT <gold> <hp> <capacity>`: reset the run. gold 0..1e9, hp 1..1e9, capacity 1..1000.
- `ADD <id> <depth> <threat> <reward>`: depth 1..100, threat 1..1000, reward 0..100000.
  Duplicate ids are rejected, as are adds beyond capacity and adds while dead.
- `UPDATE <id> <threat> <reward>`: replace the numbers of an unexplored room.
- `REMOVE <id>`: delete a room and make its slot available.
- `DELVE <id> <power>`: resolve an unexplored room. If power >= threat the room
  becomes cleared and loot is `reward + depth * 10`; otherwise it becomes failed
  and yields no loot. A winning delve costs `threat / 4` hp (floor); a losing
  delve costs `threat - power` hp. hp is clamped at zero and sets dead.
- `UNDO`: restore the state before the latest successful mutation, including
  gold, hp, dead and room status. It is legal while dead.
- `QUERY ALL`, `QUERY STATUS <status>`, `QUERY DEPTH <min> <max>`,
  `QUERY PREFIX <prefix>`: list matching rooms in ascending id order.
- `RANK <k>`: rank cleared rooms by `reward * 10000 / threat`, then reward
  descending, threat ascending, and id ascending.
- `STATS`: report room counts, resources, cleared loot, integer averages,
  best cleared depth, action count and the dead flag.
- `QUIT`: stop processing immediately.

## Errors

Unknown commands, wrong arity, malformed integers or identifiers print
`ERR SYNTAX`. Values outside a documented domain print `ERR DOMAIN`. State
conflicts use `ERR EXISTS`, `ERR NOTFOUND`, `ERR FULL`, `ERR STATE`,
`ERR DEAD`, and `ERR LIMIT`. Every error is one stdout line and the process
continues with exit code 0.
