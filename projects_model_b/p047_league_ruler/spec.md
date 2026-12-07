# League Ruler (Model B)

A deterministic league-management engine. Commands arrive on stdin, one per line;
results are written to stdout. Blank lines are ignored. `EXIT` (or `QUIT`) ends the
session with exit code 0. Every invalid command prints an `ERR <CODE>` line, never
changes state, and keeps the process alive.

## Commands

### REGISTER
`REGISTER id=<id> name=<name> budget=<int> rating=<int>`
Creates a team. Up to 24 teams, 8 players per team.

### CONTRACT
`CONTRACT team=<id> player=<id> salary=<int> impact=<int>`
Adds a player to a team, deducts salary from the budget and raises the team rating.
Players are globally unique.

### PLAY
`PLAY home=<id> away=<id> hg=<int> ag=<int>`
Plays one deterministic match. The score is supplied; no randomness is used.
Standings and club finances are updated. Gate and prize income are integer amounts.
A win is worth 3 points, a draw 1 point, a loss 0.

### ROLLBACK
`ROLLBACK steps=<int>`
Restores the state before the last N mutations. Only successful `REGISTER`,
`CONTRACT` and `PLAY` commands create history entries.

### FILTER
`FILTER min_points=<int> max_budget=<int>`
Prints teams with at least `min_points` and at most `max_budget`, ordered by the
league ranking (points, goal difference, goals scored, then id).

### LEADERBOARD
`LEADERBOARD limit=<int>`
Prints the top K teams with a one-based position.

### REPORT
`REPORT` prints aggregate league metrics. `REPORT id=<team>` prints the selected
team plus its contracts. Median points use exact integer arithmetic.

### EXIT
`EXIT` terminates with status 0. `EOF` has the same effect.

## Error codes
`SYNTAX`, `ARG`, `BOUNDS`, `DUPLICATE`, `NOT_FOUND`, `POLICY`, `ROLLBACK`.

## Integer policy
All numeric fields are bounded integers. There is no floating-point arithmetic,
no clock, no external I/O, and no unseeded random source.
