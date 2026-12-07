# Board Game Score Tracker

A deterministic line-protocol CLI for tracking scores across board-game sessions.
Every command is one line. Blank lines are ignored. Invalid commands print an
`ERR` line and keep the session alive. `QUIT` prints `OK BYE` and exits 0; EOF
also exits 0.

## Session model

`INIT <game> <player1> <player2> ...` starts a fresh session (2..8 players).
Game names are 1..20 ASCII alphanumerics/underscores; player names are 1..16
ASCII alphanumerics/underscores and must be unique. A new INIT clears history.

Scores are integers. A rule is either OFF or a threshold/bonus pair. While ON,
a raw score greater than or equal to the threshold gains the integer bonus.

## Commands and output

- `INIT <game> <p...>` -> `OK INIT <game> players=<n>`
- `SCORE <player> <raw>` -> `OK SCORE <player> raw=<r> applied=<a> total=<t> turn=<n>`
- `RULE <threshold> <bonus>` -> `OK RULE ON threshold=<t> bonus=<b>`
- `RULE OFF` -> `OK RULE OFF threshold=0 bonus=0`
- `UNDO [count]` -> `OK UNDO <done> turn=<n>` (count defaults to 1; clamped to history length)
- `RANK [top]` -> `OK RANK <shown>` followed by `<pos> <player> <total> <plays>` lines
- `QUERY <player>` -> `OK QUERY <player> total=<t> plays=<p> best=<b> last=<l> rank=<r>`
- `STATS` -> `OK STATS players=<n> turns=<t> total=<s> mean=<m> median=<md> high=<h> leader=<name> rule=<ON|OFF> threshold=<th> bonus=<b>`

Ranking order is descending total, then ascending player name. Rank numbers are
ordinal positions in that ordering. `best` is the maximum applied score seen
(initialised to 0). `last` is 0 before any score. STATS mean is truncation toward
zero of total/turns (0 when there are no turns); median is the lower median of
player totals after ascending sort.

## Limits and errors

Raw scores and rule values are in [-1000,1000]; threshold in [-500,500]; bonus
in [-500,500]. UNDO count is 1..100. RANK top is 1..8 (values above the player
count are clamped). History holds at most 1024 successful actions.

Errors: `ERR UNKNOWN_COMMAND`, `ERR NOT_INITIALIZED`, `ERR ARG`,
`ERR UNKNOWN_PLAYER`, `ERR DUPLICATE_PLAYER`, `ERR NO_HISTORY`,
`ERR TOO_MANY_PLAYERS`. All errors exit 0 and do not change state.
