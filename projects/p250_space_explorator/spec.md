# Space Explorator CLI

A deterministic stdin/stdout catalog of celestial bodies. Each line is one command;
blank lines are ignored; `QUIT` or end of input exits with status 0. Invalid input
prints a single `ERR <CODE>` line and processing continues.

## Entity
`id` (1-16 chars, lowercase letter then lowercase letters/digits/underscore),
`name` (1-24 chars, letters/digits/_/-), `type` in planet|moon|dwarf|asteroid|comet,
`dist` 0..100000 (million km), `radius` 0..100000 (km), `moons` 0..1000.
Derived score = radius * 3 + moons * 50 - dist.

## Commands
- `ADD <id> <name> <type> <dist> <radius> <moons>` -> `OK ADD <id>`
- `UPDATE <id> <field> <value>` (field name|type|dist|radius|moons) -> `OK UPDATE <id>`
- `DELETE <id>` -> `OK DELETE <id>`
- `UNDO` -> `OK UNDO <add|update|delete>`; empty stack -> `ERR NO_HISTORY`
- `LIST <type|ALL> [max_dist]` -> rows `id name type dist radius moons score`, then `END <n>`
- `TOP <score|dist|radius|moons> <k>` -> rows `rank id value` (metric desc, id asc), `END <n>`
- `ROUTE <start> <budget>` -> greedy nearest-distance tour (hop cost = |dist difference|,
  id asc tie-break) while the budget allows, then `ROUTE <ids...>`, `COST <total>`, `END <count>`
- `STATS` -> COUNT, DIST_TOTAL, DIST_MEAN (floor), RADIUS_MEDIAN (lower median),
  MOONS_TOTAL, TOP_TYPE (count desc, name asc; `none` if empty), `END <n>`

## Errors
`ERR ARG_COUNT`, `ERR ID`, `ERR NAME`, `ERR TYPE`, `ERR VALUE`, `ERR DUP`,
`ERR NOT_FOUND`, `ERR FIELD`, `ERR NO_HISTORY`, `ERR UNKNOWN_CMD`.
