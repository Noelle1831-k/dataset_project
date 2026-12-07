# Space Colony Manager (Model B)

Deterministic stdin/stdout colony simulation. One colony is initialized with a name and planet, then structures are built and upgraded, ticks are advanced, state can be rolled back, and reports expose deterministic metrics.

## Commands
- `INIT name=<n> planet=<mars|europa|terra>` creates a fresh colony and clears history.
- `BUILD kind=<hab|lab|extractor|solar>` adds a level-1 structure and spends scaled resources.
- `UPGRADE id=<S#>` raises a structure by one level up to level 5.
- `STEP ticks=<1..50>` advances deterministic production, upkeep, morale and population.
- `ROLLBACK steps=<n>` restores the snapshot before the last `n` mutating commands.
- `FILTER [kind=] [min_level=] [max_level=] [sort=id|level|kind] [desc=0|1] [top=]` lists structures.
- `REPORT` prints colony state, resource, population and metric lines.
- `EXIT` or `QUIT` ends the session with status 0; EOF also ends cleanly.

## Error contract
Every malformed or illegal action prints one `ERR ...` line and keeps the process alive with exit code 0. State-changing commands that fail do not mutate state or history. Blank input lines are ignored.
