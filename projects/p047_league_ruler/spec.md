# League Ruler CLI Specification

League Ruler is a deterministic, turn-free football league manager. Commands
arrive on standard input, one per line. Results are written to standard output.
Blank lines are ignored; `EOF` or `QUIT` exits with status 0.

## Global Model

`INIT <budget> <wage_cap>` starts (or resets) a league. Budget and wage cap are
non-negative integers at most 1,000,000,000. Every command except `INIT` and
`QUIT` requires an initialized league. A failed command never changes state.

Teams have a unique numeric id (1..999), a short name, a market size (1..5),
fan base (`market * 1000` initially), and standings totals. Players have a
unique numeric id (1..9999), a team, name, role (`GK`, `DEF`, `MID`, `FWD`),
rating (1..100), and annual salary. Salaries are paid from the league budget
when a contract starts and are added to the wage bill. Renegotiation adjusts
the budget by the salary difference. Releasing a player refunds the salary and
removes the player.

Capacity: at most 64 teams, 512 players, and 2048 recorded mutations per league.

## Commands

- `INIT <budget> <wage_cap>` -> `OK INIT budget=<b> wage_cap=<w>`
- `TEAM <id> <name> <market>` -> `OK TEAM id=<id> name=<name> market=<m> fanbase=<f>`
- `SIGN <player> <team> <name> <role> <rating> <salary>` ->
  `OK SIGN id=<p> team=<t> role=<r> rating=<g> salary=<s> budget=<b> wage_bill=<w>`
- `MATCH <home> <away> <home_goals> <away_goals>` ->
  `OK MATCH home=<h> away=<a> score=<hg>-<ag> revenue=<rev> budget=<b>`
- `UPDATE <player> <rating> <salary>` ->
  `OK UPDATE id=<p> rating=<g> salary=<s> budget=<b> wage_bill=<w>`
- `RELEASE <player>` ->
  `OK RELEASE id=<p> budget=<b> wage_bill=<w>`
- `UNDO <n>` -> `OK UNDO n=<n> remaining=<left> budget=<b>`
- `QUERY TEAM <id>` -> one `TEAM ...` line (details below)
- `QUERY PLAYERS <team|ALL> <role|ALL>` -> `COUNT <n>` followed by sorted
  `PLAYER ...` lines (ascending player id)
- `QUERY STANDINGS` -> `STANDINGS <n>` followed by `ROW ...` lines
- `QUERY TOP <k>` -> `TOP <n>` followed by `RANK ...` lines
- `STATS` -> four aggregate/report lines
- `QUIT` -> exit 0. `QUIT` with arguments produces `ERR ARG`.

## Match Rules

Goals are integers 0..99 and the teams must differ. Each side's played, goals
for, goals against, and points (win 3, draw 1) are updated. Match revenue is:

`market * 1500 + home_fanbase * 3 + (home_goals + away_goals) * 200`,
plus 800 for a home win or 300 for a draw. Revenue is added to the budget.

Fan-base changes are integer and clamped at zero:
- home win: home `+ market*50 + home_goals*20`, away `- away_market*10`
- draw: both `+ market*10`
- away win: home `- home_market*20`, away `+ away_market*30 + away_goals*10`

## Query Formats

`QUERY TEAM <id>`:
`TEAM id=<id> name=<name> market=<m> fanbase=<f> played=<p> won=<w> drawn=<d> lost=<l> gf=<gf> ga=<ga> gd=<gd> points=<pts>`

`QUERY PLAYERS ...`:
`PLAYER id=<id> team=<team> name=<name> role=<role> rating=<rating> salary=<salary>`

Standings sort: points descending, goal difference descending, goals for
descending, team id ascending. `ROW rank=<i> team=<id> name=<name> played=<p> points=<pts> gd=<gd> gf=<gf>`.

Top players sort: rating descending, salary ascending, id ascending.
`RANK <i> id=<id> name=<name> team=<team> rating=<rating> salary=<salary>`.

`STATS` lines:
```
STATS teams=<n> players=<n> budget=<b> wage_bill=<w> cap=<c> matches=<m> goals=<g> revenue=<rev>
LEADER team=<id|0> name=<name|NONE> points=<pts> gd=<gd>
ROLE GK count=<n> avg=<floor mean>
ROLE DEF count=<n> avg=<floor mean>
ROLE MID count=<n> avg=<floor mean>
ROLE FWD count=<n> avg=<floor mean>
```

## Errors

All errors print exactly one line `ERR <CODE>` and do not terminate the process.
Codes: `SYNTAX`, `ARG`, `NO_INIT`, `EXISTS`, `NOT_FOUND`, `WAGE_CAP`, `BUDGET`,
`SELF_MATCH`, `LIMIT`, `UNDO_RANGE`.

Numbers accepted by the parser contain decimal digits only. Parsing is
integer-only; there is no floating point arithmetic anywhere.
