# SportsTeamStats — line protocol spec

## Data model
A *game* record has fields:
- `id` positive integer (unique)
- `team` non-empty token, max 30 chars, no whitespace
- `goals` >= 0
- `assists` >= 0
- `shots` >= 0 (shots on target)
- `possession` integer 0..100 (percentage)
- `points` derived = `goals * 3` (win points)

## Commands (one per line, whitespace separated, case-sensitive)
1. `ADD id team goals assists shots possession` — create game. Duplicate id -> `ERR DUP_ID`.
2. `UPDATE id field value` — field in {team,goals,assists,shots,possession}. Unknown id -> `ERR NO_ID`.
3. `DELETE id` — remove game. Unknown id -> `ERR NO_ID`.
4. `GOAL id n` — add `n` goals to game; recompute points. Unknown -> `ERR NO_ID`.
5. `QUERY id` — print `GAME id team goals assists shots possession points`. Unknown -> `ERR NO_ID`.
6. `TOP k [minGoals]` — rank games by points desc, then goals desc, then team asc, then id asc. Print up to `k` rows. `k<=0` -> `ERR ARG`.
7. `STATS [team]` — aggregate over all games (or one team). Print counts, integer means (floor), best team.
8. `UNDO` — revert the last mutating command (ADD/UPDATE/DELETE/GOAL). Empty history -> `ERR EMPTY`.

`EOF` or `QUIT` exits 0. Blank lines ignored. Any malformed line -> `ERR SYNTAX` and continue.

## Error codes
`ERR SYNTAX`, `ERR ARG`, `ERR NO_ID`, `ERR DUP_ID`, `ERR EMPTY` — always printed to stdout, exit code stays 0.

## Integer parity
All arithmetic is integer only. Means use floor division on non-negative sums:
mean = sum / count. No floating point anywhere.
