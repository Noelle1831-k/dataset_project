# SportsPlayer Connect (Model B)

Pure stdin -> stdout coordination engine. Athletes register a sport, skill (1..10), and weekly availability (1..40). Matching prefers same-sport athletes by smallest availability gap, then skill gap, then id.

## Protocol
Blank lines are ignored. `EXIT`, `QUIT`, or EOF ends with status 0. Every successful command prints a canonical line; invalid input prints `ERR <CODE>` and continues.

- `REGISTER id name sport skill avail` -> `OK REGISTER id name sport skill avail`
- `UPDATE id field=value` (name, sport, skill, avail) -> `OK UPDATE id field=value`
- `REMOVE id` -> `OK REMOVE id`
- `MATCH id` -> `MATCH id partner avail_gap=N skill_gap=N score=N`
- `FILTER key=value...` keys sport, skill_min, avail_min, avail_max, sort (skill|avail|id), limit -> `FILTER n` then `ROW ...`
- `ROLLBACK n` -> restores the registry before the last n mutations
- `INSPECT id` -> `ATHLETE ...`
- `STATS` -> aggregate metrics and leaderboard

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`, `ERR FIELD`.

All arithmetic is non-negative integer arithmetic. Scores use basis points where noted. Ties resolve by ascending athlete id.
