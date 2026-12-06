# Safari Adventure CLI

Pure stdin to stdout safari expedition engine. Blank lines are ignored; `QUIT` or EOF
ends the process with status 0. All numeric arithmetic is non-negative integer
arithmetic and every command is deterministic.

## Commands

- `INIT <terrain> <water> <supplies>` resets the expedition. Terrain is one of
  `savanna`, `delta`, `highland`; resources are integers in `0..100000`.
- `ADD <id> <species> <habitat> <rarity> <points>` adds a sighting. IDs are unique,
  at most 16 characters, rarity is `1..5`, points are `1..1000`, and capacity is 64.
- `TRACK <id> <distance>` marks an animal tracked and adds distance. Water cost is
  `distance * terrain_factor` (savanna 1, delta 2, highland 3) and supply cost is 1.
- `PHOTO <id> <quality>` photographs a tracked animal. Quality is `1..10`; supply
  cost is quality and water cost is 2.
- `REMOVE <id>` deletes a sighting.
- `UNDO` restores the state before the most recent successful mutation.
- `QUERY STATE | LIST <habitat|any> <tracked|untracked|any> | RANK <k> | STATS`
  reports state, filtered rows, deterministic top scores, or aggregate statistics.

Ranking order is score descending, rarity descending, then ID ascending. Errors print
`ERR <CODE>` on stdout and never terminate the process.
