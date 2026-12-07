# SportGame Match Simulation (Model-B)

Deterministic stdin/stdout turn engine for virtual sport matches. Integer-only
arithmetic, seeded action rolls, checkpoint undo and aggregate reporting.

## Commands

- `INIT id=<id> home=<name> away=<name> venue=<HOME|AWAY|NEUTRAL> weather=<CLEAR|RAIN|WIND> seed=<int>`
  creates a match at tick 0 with a full undo checkpoint.
- `ACT id=<id> side=<home|away> type=<shot|pass|press|foul>`
  advances one tick and resolves the action from a seeded integer roll.
- `UNDO id=<id> [count=<1..50>]` replays the newest checkpoints (default 1).
- `STATE id=<id>` prints the compact match state line.
- `SCORE id=<id>` prints the statistical report line with pass accuracy in basis points.
- `LEADERBOARD [sort=<pts|goals|shots|acc>] [limit=<1..10>]`
  prints a deterministic top-K table (default pts, 3).
- `EXIT` (or `QUIT`, EOF) stops the loop with exit code 0.

## Resolution rules

Roll for tick `t`, side ordinal `s`, type ordinal `k`:
`r = (abs(seed) * 1103515245 + t * 12345 + s * 7 + k * 13) % 1000`.

- shot chance = `180 + weather(CLEAR +60, RAIN -40, WIND -20) + home-venue bonus 30`.
  `r < chance` -> `GOAL`; `r < chance + 250` -> `SAVED`; else `OFF`.
- pass threshold = `700 + (CLEAR +40, RAIN -90, WIND -60)`;
  `r < threshold` -> `COMPLETE`, else `INTERCEPTED`.
- press: `r < 421` -> `TAKEN`, else `BEATEN`.
- foul: `r < 81` -> `RED`, `r < 301` -> `YELLOW`, else `PLAYON`.

All rolls and counters are non-negative integers; accuracy uses floor division
`completed * 10000 / attempts`, reported as `0` when there are no attempts.

## Output grammar

`OK ...`, `STATE ...`, `SCORE ...`, `RANK ...`, `ERR <CODE>` (never a crash).
Errors: `SYNTAX`, `ARG`, `DUP`, `NOTFOUND`, `EMPTY`. Invalid lines keep exit 0.
