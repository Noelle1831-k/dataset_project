# Dice Tower Simulator — Model B Protocol

The engine reads whitespace-separated command lines from stdin and writes one
canonical response line (or block) per command. Blank lines are ignored. All
errors print `ERR <CODE>` and never change state. `QUIT` and `EXIT`, like EOF,
end the process with exit code 0.

## Commands

### INIT key=value...
Create or reset a session. Optional keys: `seed` (0..2147483647, default 1),
`players` (1..8, default 2), `dice` (1..6, default 2), `sides` (2..20, default 6).
Unknown or duplicate keys are errors. Response:
`OK INIT seed=<n> players=<n> dice=<n> sides=<n>`

### ROLL
Advance the next player's turn and produce dice from a 31-bit LCG. No arguments.
Response: `OK ROLL seq=<n> player=<n> round=<n> dice=<d1,d2,...> total=<sum>`.
Each roll is one turn; round is `(seq-1)//players + 1`.

### UNDO
Remove the newest roll and restore the pre-roll seed/turn. Response:
`OK UNDO seq=<n> restored_seed=<n>`. An empty history returns `ERR EMPTY`.

### STATE
Show session counters. Response:
`OK STATE seed=<n> players=<n> dice=<n> sides=<n> rolls=<n> player=<next> round=<round> scores=<p1,p2,...>`

### FILTER [player=<id>] [min=<n>] [max=<n>] [order=asc|desc] [limit=<n>]
Filter recorded rolls by inclusive total range and optional player, sort by total
then sequence (sequence ascending even for descending totals), cap with limit
(default 100, range 1..1000). The first line is `OK FILTER count=<n>` and each
selected record is a `ROW seq=... player=... round=... dice=... total=...` line.

### STATS
Require at least one roll. Emit:
`OK STATS rolls=<n> total=<n> mean=<n> median=<n> high=<n> low=<n>`
then one `PLAYER id=<id> rolls=<n> total=<n> mean=<n>` per player, then ranked
`RANK id=<id> score=<n> rank=<n>` (score desc, id asc). Mean and even-count
median use non-negative floor integer division.

## Numeric policy
All scoring is integer. The generator is
`next = (seed * 1103515245 + 12345) mod 2^31`; each die is `(next mod sides)+1`.
No clock, files, network or external libraries participate.
