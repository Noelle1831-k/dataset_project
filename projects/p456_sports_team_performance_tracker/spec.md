# Sports Team Performance Tracker (p456)

Line protocol on stdin, one command per line, EOF or `QUIT` exits 0. Blank lines ignored.

## State
- Team: `tid`, `name`
- Game: `gid`, `tid`, `goals`, `assists`, `shots`, `poss` (possession in basis points, 0..10000)

## Commands
- `TEAM <tid> <name>` -> `OK TEAM <tid>`; duplicate `ERR DUP_TEAM`
- `GAME <gid> <tid> <goals> <assists> <shots> <poss>` -> `OK GAME <gid>`; duplicate `ERR DUP_GAME`; unknown team `ERR NO_TEAM`
- `UPDATE <gid> <goals> <assists> <shots> <poss>` -> `OK UPDATE <gid>`; unknown `ERR NO_GAME`
- `DEL <gid>` -> `OK DEL <gid>`
- `LIST <tid>` -> `GAME <gid> <tid> <goals> <assists> <shots> <poss>` per game ordered by gid asc; `ERR NO_TEAM` when unknown, `OK LIST EMPTY` when team has no games
- `STATS <tid>` -> `STATS <tid> games=<n> goals=<g> assists=<a> shots=<s> poss=<mean> rating=<r> best=<gid|->`
  - mean possession = floor(sum / n); empty team -> zeros and `best=-`
  - rating = mean_goals*300 + mean_assists*200 + mean_shots*50 + mean_poss//100
- `STATS <tid> <tid2>` -> two STATS lines then `CMP <a> <b> rating_diff=<d> goals_diff=<d> poss_diff=<d> verdict=<A|B|TIE>`
- `RANK <k>` -> `RANK <pos> <tid> <rating>` ordered by rating desc, total goals desc, mean poss desc, tid asc; up to k teams
- `UNDO` -> `OK UNDO <n>` where n is remaining history depth; `ERR NOTHING` when empty

## Validation
ids: 1..16 chars alnum/`_`/`-`; names: 1..32 chars, first alpha, rest alnum/`_`/`-`.
goals/assists/shots: 0..10000. poss: 0..10000.
Errors: `ERR SYNTAX` unknown command, `ERR USAGE` wrong arity, `ERR BAD_ARG` non-integer, `ERR BAD_STAT`, `ERR BAD_POSS`, `ERR BAD_NAME`, `ERR BAD_ID`, `ERR DUP_TEAM`, `ERR NO_TEAM`, `ERR DUP_GAME`, `ERR NO_GAME`.

Every command exits 0; invalid input never crashes the engine.
