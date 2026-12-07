# Dungeon Puzzler — Deterministic CLI Specification

Pure `stdin` -> `stdout` line protocol. Blank lines and `#` comment lines are ignored.
`QUIT` or EOF terminates with exit code 0. All diagnostics go to stdout as `ERR <CODE>`.

## Commands

| Command | Arguments | Success output |
|---|---|---|
| `INIT` | `<rooms 1..40> <gold 0..100000>` | `OK INIT <rooms> <gold>` |
| `ADD` | `<room> <KIND> <difficulty 1..100> <reward 0..5000>` | `OK ADD <id>` |
| `HINT` | `<id>` | `OK HINT <id> <hints> <gold>` |
| `SOLVE` | `<id>` | `OK SOLVE <id> <gain> <gold>` |
| `MOVE` | `<room>` | `OK MOVE <room> <cost> <gold>` |
| `QUERY` | `<room|ALL> <KIND|ALL> [minDiff]` | `COUNT n` + puzzle lines + `END n` |
| `RANK` | `<k 1..20>` | `RANK pos id metric` lines + `END n` |
| `UNDO` | – | `OK UNDO <remaining>` |
| `STATS` | – | `STATS total solved score gold moves mean median maxdiff hard` |
| `STATE` | – | `STATE room rooms gold score moves seq history` |

`KIND` is one of `LOGIC`, `RIDDLE`, `TRAP`, `MAZE`.

## Semantics

- `ADD` appends a puzzle with auto id `seq+1`, `hints=0`, `solved=0`, in the given room.
- `HINT` costs 5 gold, requires `hints < 3` and an unsolved puzzle, and increments hints.
- `SOLVE` requires the puzzle to be in the player's current room and unsolved. Hint cost is
  `difficulty // 2 + hints * 3`; reward is added to gold. Score gain is the exact integer
  `(reward * 100 + difficulty * 5) // (difficulty + hints * 2 + 1)`.
- `MOVE` costs `abs(target - room) * 2` gold, increments `moves` by 1, and is rejected when
  the target equals the current room or when gold is insufficient.
- `QUERY` lists puzzles matching an optional minimum difficulty, ascending by id.
  Puzzle line: `PUZZLE <id> <room> <kind> <difficulty> <reward> <hints> <solved>`.
- `RANK` orders unsolved puzzles by metric `(reward * 1000) // (difficulty + hints * 10 + 1)`
  descending, then difficulty ascending, then id ascending, and emits at most `k` entries.
- `UNDO` restores the snapshot preceding the most recent mutating command.
- `STATS` uses the lower median `sorted_diff[(n-1)//2]`, integer mean `sum // n` (0 when empty),
  and counts hard puzzles with `difficulty >= 70`.

## Error codes

`ARG` malformed arity/token, `RANGE` numeric out of range, `KIND` unknown puzzle kind,
`ID` unknown puzzle, `ROOM` puzzle not in the current room, `SOLVED` already solved,
`GOLD` insufficient gold, `HINTS` hint budget exhausted, `SAME` move to the current room,
`UNDO` empty history, `INIT` command before `INIT`, `CMD` unknown command.

Every error leaves state untouched and the process still reaches exit code 0.
