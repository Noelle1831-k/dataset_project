# FunMatch Model-B CLI Specification

FunMatch distills a themed memory-card game into a deterministic stdin/stdout
protocol. Player profiles choose a theme (`animals`, `sports`, `emojis`) and a
difficulty (`easy`, `normal`, `hard`). A completed game is represented by the
number of matching pairs found, total moves, and elapsed milliseconds. Scores
use non-negative integer arithmetic only.

## Commands

- `REGISTER name=<id> theme=<theme> difficulty=<level>` creates a profile.
- `UPDATE name=<id> [theme=<theme>] [difficulty=<level>]` changes a profile.
- `REMOVE name=<id>` deletes a profile.
- `PLAY player=<id> moves=<n> matches=<n> time_ms=<n>` records a game.
- `ROLLBACK steps=<n>` restores a journal snapshot and discards those entries.
- `FILTER [theme=<theme>] [difficulty=<level>] [min_score=<n>]` reports filtered
  statistics and matching rows.
- `LEADERBOARD top=<1..10> [theme=<theme>] [difficulty=<level>] [min_games=<n>]`
  ranks players.

`EXIT`, `QUIT`, or end-of-input terminates successfully. Blank lines are ignored.
Commands and field values are case-insensitive; player identifiers are
canonicalized to lowercase.

## Pair targets and scoring

Easy targets 6 pairs, normal 10, hard 15. A game must have
`0 <= matches <= target`. The integer score is:

```
base = matches * 100 + (matches == target ? 400 : 0)
penalty = max(0, moves - matches) * 6 + (time_ms // 1000) * 2
score = max(0, (base - penalty) * difficulty_multiplier)
```

Multipliers are easy 1, normal 2, hard 3. `best` is the highest score seen.

## Journal

Every successful REGISTER, UPDATE, REMOVE, or PLAY records the complete
pre-change registry. `ROLLBACK steps=n` restores the state from `n` mutations
ago and removes the last `n` entries. A rollback with no journal yields
`ERR EMPTY`; an over-large count yields `ERR RANGE`.

## Stable output

FILTER prints `COUNT`, `AVG` (floor mean), `MEDIAN` (lower median), `P90`
(nearest-rank percentile), `OUTLIERS` (values greater than twice the floor mean
when the mean is nonzero, otherwise positive values), then rows ordered by best
score descending and name ascending. LEADERBOARD orders by score descending,
games descending, then name ascending, with `RANK` rows.

Any malformed or invalid operation prints one `ERR <CODE>` line and continues
with exit code 0. Error codes are `SYNTAX`, `ARG`, `NAME`, `THEME`,
`DIFFICULTY`, `DUPLICATE`, `NOT_FOUND`, `MOVES`, `MATCHES`, `TIME`, `TOP`,
`EMPTY`, and `RANGE`.
