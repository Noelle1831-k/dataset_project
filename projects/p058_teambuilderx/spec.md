# TeamBuilderX CLI Specification

Deterministic, integer-only management simulation. Input is whitespace-tokenized
stdin, one command per line. Blank lines are ignored; `QUIT` or EOF exits `0`.
Malformed or invalid commands print exactly one `ERR <CODE>` line and processing
continues. All successful mutations are recorded for undo.

## Commands

- `INIT <team_id> <name> <sport> <budget>` creates a team. Budget is a
  non-negative integer number of cents.
- `SIGN <team_id> <player_id> <name> <position> <salary> <rating>` recruits a
  player. Position is `GK`, `DEF`, `MID`, or `FWD`. Salary is deducted from the
  team budget. Rating is in `1..100`; a team has at most 12 players.
- `TRAIN <player_id> <units>` trains with `1 <= units <= 10`. Rating rises by
  `2*units`, capped at 100. Cost is `units*(rating+25)*10`, paid by the club.
- `RELEASE <player_id>` removes the player and refunds `salary/2` to the club.
- `MATCH <home_id> <away_id>` simulates same-sport clubs with non-empty rosters.
  Team power is the sum of player rating plus position bonus (`GK 3`, `DEF 5`,
  `MID 4`, `FWD 6`). Goals: home `(power*3+60)/100`, away `(power*3+20)/100`.
  Win earns 3 table points, draw 1, loss 0.
- `QUERY TEAM <team_id>` prints a team summary and rating-sorted roster.
- `QUERY PLAYER <player_id>` prints one player record.
- `QUERY STATS <team_id>` prints roster payroll, integer average/median ratings,
  goals and `win_percent_bp = wins*10000/matches`.
- `QUERY RANK <sport|ALL> <k>` ranks clubs by points, wins, power, then id.
- `UNDO <steps>` reverts up to the requested number of successful mutations.

## Output forms

`OK INIT <id> <budget>`
`OK SIGN <pid> <tid> <rating> <budget>`
`OK TRAIN <pid> <old> <new> <budget>`
`OK RELEASE <pid> <refund> <budget>`
`OK MATCH <home> <away> <hg> <ag> <HOME|AWAY|DRAW>`
`OK UNDO <reverted> <remaining>`
`TEAM <id> <name> <sport> <budget> <players> <w> <d> <l> <pts> <power>`
`PLAYER <pid> <name> <team> <pos> <rating> <salary> <training> <apps>`
`STATS <id> <players> <payroll> <avg> <median> <max> <gf> <ga> <win_bp> <power>`
`R <pos> <id> <pts> <w> <d> <l> <power>`
`RANK 0`

## Error codes

`SYNTAX TEAM_NOT_FOUND TEAM_EXISTS PLAYER_NOT_FOUND PLAYER_EXISTS BUDGET
CAPACITY RATING SALARY SPORT SAME_TEAM ROSTER VALUE LIMIT`

Tie-breaking and all averages use non-negative integer division only.
