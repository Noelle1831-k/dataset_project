# Fantasy Town Builder (Model B)

Pure line-oriented stdin/stdout simulation. Blank lines are ignored and `EXIT` or `QUIT` stops with status 0.
Every invalid request prints one `ERR <CODE>` line and leaves the town unchanged.

## Commands
- `INIT [gold=N mana=N wood=N pop=N happy=N]` resets resources, tick, and journal to defaults.
- `BUILD id=NAME type=shop|tavern|tower|park|shrine x=0..19 y=0..19 [tier=1..3]` pays type/tier construction costs.
- `UPGRADE id=NAME` advances one tier and pays half the base cost of the next tier.
- `DEMOLISH id=NAME` removes a building and refunds 25% of all invested resources.
- `STEP n=1..20` advances deterministic ticks with production, upkeep, happiness, and population changes.
- `REPORT mode=summary|inspect|list|leaderboard|stats [filters]` emits canonical report rows.
- `UNDO n=1..20` restores one saved pre-mutation snapshot and discards newer history.

Scores, costs, upkeep, and metrics are exact integers; no floating point or random source is used.
