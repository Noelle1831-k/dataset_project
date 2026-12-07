# Board Game Challenge Creator

All input is line-oriented stdin. Blank lines are ignored. `QUIT` or EOF exits 0.
Every successful command prints one or more uppercase records. Every invalid
command prints exactly `ERR <CODE>` and does not mutate state.

## Definitions
A challenge has an id, a display name, a player range 1..8 with min <= max,
difficulty 1..5, victory mode SCORE or MISSIONS, target 1..1000000, a budget
0..1000000, missions, and recorded playthroughs. Ids are 1..16 characters of
letters, digits, `_` or `-`. Mission ids are unique inside their challenge.
Player ids are unique inside their challenge.

A mission has points 0..100000, cost 0..100000 and required flag 0 or 1.
A playthrough supplies a raw score, an extra resource spend, and a comma list
of claimed mission ids (or `-` for none). Total score is raw score plus mission
points. Total spend is extra spend plus mission costs. A playthrough is valid
when spend <= budget, total score >= target, and, for MISSIONS mode, every
required mission is claimed. A required mission can only be created before the
first playthrough; otherwise the command fails with `ERR LATE_REQUIRED`.

## Commands
- `CREATE cid name minp maxp difficulty mode target budget`
- `MISSION cid mid points cost required`
- `LIMIT cid budget` (updates the challenge budget)
- `PLAY cid pid rawscore extra_spend missions`
- `UNDO cid` (rolls back the last state transition for this challenge)
- `QUERY cid INFO|PLAYS|MISSIONS|VALID|INVALID`
- `RANK cid k` (k >= 1; sorted by total desc, spend asc, player id asc)
- `STATS cid`
- `QUIT`

## Outputs
- `OK CREATED cid`
- `OK MISSION cid mid`
- `OK LIMIT cid budget`
- `OK PLAY pid total spend valid`
- `OK UNDO cid kind`
- `CHALLENGE cid name minp maxp difficulty mode target budget missions plays`
- `PLAY pid raw mission_bonus total extra mission_cost spend valid`
- `MISSION mid points cost required`
- `RANK cid count` then `ENTRY pos pid total spend valid`
- `STATS cid plays valid avg_total avg_spent best worst mission_count required_count`

Integer divisions are floor divisions of non-negative values. The ranking
tie-break is total score descending, spend ascending, then player id ascending.

## Errors
`ERR BAD_ARGS`, `ERR BAD_ID`, `ERR DUP_ID`, `ERR UNKNOWN_ID`, `ERR RANGE`,
`ERR BAD_MODE`, `ERR DUP_MISSION`, `ERR DUP_PLAYER`, `ERR UNKNOWN_MISSION`,
`ERR DUP_CLAIM`, `ERR LATE_REQUIRED`, `ERR BAD_FLAG`, `ERR NO_UNDO`, `ERR UNKNOWN_COMMAND`.
