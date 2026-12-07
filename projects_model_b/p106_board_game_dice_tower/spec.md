# Dice Tower CLI

Pure stdin to stdout. Commands are uppercase; keys are lowercase. Blank lines are ignored.
All valid commands print one or more result lines. Any invalid command prints `ERR <CODE>`
and keeps the engine alive. `EXIT`, `QUIT`, or EOF exits with status 0.

## Commands

- `INIT tower=<name> dice=<1..6> sides=<2..12> seed=<0..9999>` resets state.
  Prints `OK INIT tower=... dice=... sides=... seed=...`.
- `ROLL player=<name>` appends a deterministic roll. Names are 1..24 lowercase letters.
  Dice values derive from seed, roll sequence, player index, and die index. Maximum
  boost is deterministic. Prints `ROLL id=... player=... dice=... total=... best=...`.
- `INSPECT id=<roll-id>` prints `INSPECT id=... player=... dice=... total=... best=...`.
- `FILTER [player=...] [min_total=...] [max_total=...] [face=...]` applies a conjunction.
  Prints `FILTER count=... ids=...`; ids ascend and `ids=-` when empty.
- `LEADERBOARD top=<1..10>` orders by total descending, best descending, id ascending.
  Prints `RANK n id=... player=... total=... best=...`, or `LEADERBOARD empty`.
- `UNDO n=<1..4>` removes the newest rolls and prints `UNDO removed=... active=...`.
- `STATS` prints `STATS rolls=... sum=... mean_bp=... median=... max=... perfect=...`.
- `EXIT` stops with `BYE`.

`mean_bp` is floor(sum * 10000 / rolls). `perfect` counts rolls whose every die equals sides.
Errors: `SYNTAX`, `ARG`, `STATE`, `UNKNOWN`, `RANGE`, `NOT_FOUND`, `EMPTY`.
