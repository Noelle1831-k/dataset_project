# Virtual Animal Sanctuary — CLI Spec

Pure stdin/stdout line protocol. Blank lines are ignored. Every command answers
with exactly one `OK ...` line (LIST/TOP add item lines after the header) or one
`ERR <CODE>` line. Invalid input never crashes the process and never changes
state. `QUIT` or EOF exits with code 0.

## State
- `capacity` 1..50 (from INIT), `food` budget 0..500.
- Animal: `id` (1..16 chars, leading letter, then letters/digits/`_`), `species`
  in {deer, fox, owl, otter, bear, heron}, `age` 0..40, `health` 0..100,
  `food` 0..100, `zone` in {A, B, C, D} (default A).
- Wellness (0..1000): `health*4 + (40-age)*2 + min(food,30) + (zone-A)*5`,
  clamped to [0, 1000].

## Commands
- `INIT <capacity> <food>` — reset sanctuary, clear history. -> `OK INIT <cap> <food>`
- `RESCUE <id> <species> <age> <health> [zone]` -> `OK RESCUE <id>`
- `CARE <id> <health_delta> <food_units>` — delta -50..50, food 0..100;
  health clamps to [0,100], animal food clamps to 100, budget must cover units.
  -> `OK CARE <id> <health> <food_left>`
- `MOVE <id> <zone>` -> `OK MOVE <id> <zone>`
- `RELEASE <id>` -> `OK RELEASE <id> <species>`
- `UNDO` — restore previous state snapshot. -> `OK UNDO <depth>`
- `LIST <zone|*>` -> `LIST <n>` then n lines `<id> <species> <age> <health> <zone> <wellness>` ordered by id.
- `TOP <k>` -> `TOP <n>` then n lines `<rank> <id> <wellness>`, wellness desc then id asc.
- `STATS` -> `STATS count=<n> avg_health=<n> avg_age=<n> food_left=<n> alerts=<n> released=<n> best_zone=<z> wellness=<n>`
  (integer floor averages; `best_zone` is `-` when empty, otherwise most populated
  zone and alphabetically smallest on ties; `alerts` counts health < 25).
- `QUIT` -> `BYE <steps>`

## Error codes
`ERR SYNTAX`, `ERR UNKNOWN`, `ERR ARGS`, `ERR RANGE`, `ERR NOT_INIT`,
`ERR EXISTS`, `ERR FULL`, `ERR NO_ANIMAL`, `ERR NO_FOOD`, `ERR SPECIES`,
`ERR ZONE`, `ERR NO_UNDO`.

History keeps the 16 most recent mutations; INIT also clears history.
