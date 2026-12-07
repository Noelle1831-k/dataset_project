# Sports Team Performance Tracker (Model B)

A line-oriented, deterministic team analytics engine. Commands are uppercase and
arguments use `key=value` tokens. Blank lines are ignored. Unknown or malformed
input produces an `ERR ...` line but never aborts the session; `EXIT`, `QUIT` or
EOF terminate with status 0.

## Commands

- `REGISTER team=<name> league=<tag>` creates a team and journals the action.
- `AMEND team=<name> league=<tag>` changes league membership.
- `RECORD team=<name> goals=<n> assists=<n> shots=<n> possession=<n> result=<W|D|L>`
  appends a match; `goals <= shots` is required. Points are 3/1/0 for W/D/L.
- `REPORT team=<name> [vs=<name>]` prints integer aggregates. With `vs`, a
  `COMPARE` line compares points, goals, average possession and shot accuracy.
- `FILTER metric=<m> min=<n> [max=<n>] [league=<tag>]` lists matching teams,
  ordered by metric descending then team name ascending.
- `LEADERBOARD metric=<m> top=<k>` lists at most `k` teams by the same ordering.
- `ROLLBACK steps=<n>` reverses the newest state-changing commands.
- `EXIT` (or `QUIT`) closes the session.

Metrics are `points`, `goals`, `assists`, `shots`, `matches`, `poss_avg` and
`acc_bp`. All arithmetic is integer based. `poss_avg` is total possession divided
by matches (floor). `acc_bp` is goals per shot in basis points (floor, 10000 max).
