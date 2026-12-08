# Board Game Score Predictor (Model B)

Pure stdin-to-stdout deterministic forecasting engine for tabletop game scores.
Every command emits either one `OK`/domain line or `ERR <CODE>`; errors never
change state. Blank lines are ignored and `EXIT`, `QUIT`, or EOF terminate with
status 0.

## Commands

- `REGISTER <player_id> <game_code> <skill_bp> <strategy>`
  Registers a unique profile. IDs are 1-16 ASCII letters/digits/_/-. Game codes
  are 2-8 uppercase letters/digits. Skill is 0..10000 basis points. Strategy is
  one of `AGGRO`, `BALANCED`, `DEFENSIVE`.
  Output: `OK REGISTER <id> <game>`.
- `RECORD <player_id> <score> <table_size>`
  Appends one observed match score (0..1000) at a table of 2..8 players.
  Output: `OK RECORD <id> <score> matches=<n> avg=<n>`.
- `PREDICT <player_id> <table_size>`
  Scores a profile using a 60/40 blend of skill and observed average, plus a
  strategy/table adjustment, clipped to 0..1000.
  Output: `PREDICT <id> <game> <score>`.
- `LEADERBOARD <game_code> [top_k]`
  Ranks that game's registered players by a four-seat projection. Ties break by
  ascending player ID. Default top_k is 5; range is 1..10.
  Output header `LEADERBOARD <game> <listed>` then `RANK <rank> <id> <score>`.
- `INSPECT <player_id>` prints one canonical player line including history.
- `ROLLBACK <steps>` reverses the most recent state-changing actions (1..1000).
  If fewer actions exist, `ERR EMPTY` and no change.
  Output: `OK ROLLBACK <requested> actions=<remaining>`.
- `STATS <game_code>` rolls up all observed scores for that game using integer
  floor arithmetic. Output key=value fields for players, matches, mean, median,
  p90, min, max, and outliers (scores above mean + 250).
- `EXIT` / `QUIT` terminate successfully.

## Error codes

`SYNTAX` for unknown commands or wrong arity, `ARG` for malformed IDs, codes,
    strategies, or non-numeric values, `RANGE` for integer range violations,
`DUP` for repeated player IDs, `NOTFOUND` for unknown players, and `EMPTY` for
    impossible rollback requests. All errors continue the session and exit 0.
