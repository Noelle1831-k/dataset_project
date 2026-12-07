# p235_dice_roll_simulator

Deterministic, stdin -> stdout line-protocol dice engine (no GUI, no RNG entropy).

## Session
`INIT <dice 1..8> <sides 2..100> <seed 0..2147483646>` resets all state. Seed 0 is
normalized to 1. The generator is MINSTD: `s = (s * 48271) % 2147483647`,
each die is `s % sides + 1`. Rolls hold at most 200 records; history holds 128
snapshots (oldest dropped). INIT clears history and counters.

## Commands
- `INIT n sides seed` -> `OK INIT dice=<n> sides=<s> seed=<seed>`
- `ROLL count` (1..50) -> one line per new roll:
  `ROLL <id> <dice..> TOTAL=<t> SCORE=<s> KIND=<kind>` then `OK ROLL n=<count> sum=<sum>`
- `DROP id` -> `OK DROP <id>` (removes record, keeps id counter monotonic)
- `UNDO` -> `OK UNDO action=<label> rolls=<restored-count>` (restores last mutation batch)
- `RANK k` (1..200) -> `RANK <pos> <id> <score> <total> KIND=<kind>` then `OK RANK k=<printed>`
- `QUERY id` -> `QUERY <id> DICE=<d1,d2,...> TOTAL=<t> SCORE=<s> KIND=<kind>`
- `QUERY LOG n` (1..64) -> `LOG <seq> <ACTION> <detail>` then `OK LOG n=<printed>`
- `STATS` -> totals/mean/median/max/min/score/best id plus session counters.

Kinds: UNIFORM (all dice equal, n>=2, bonus `n*sides*5`), STRAIGHT (n>=3 and
sorted dice consecutive, bonus `25+n*3`), HIGH (total*5 >= 4*n*sides, bonus 15),
else PLAIN. `score = total*10 + bonus`.

Invalid input prints `ERR <CODE>` and never changes state; every command exits 0.
Codes: E_STATE (no INIT), E_ARGS (arity/type), E_RANGE (bounds), E_NOTFOUND,
E_EMPTY (nothing to undo), E_FULL (capacity), E_SYNTAX (unknown command).
EOF or `QUIT` terminates with exit code 0.
