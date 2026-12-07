# SportsTeamStats — Model-B Specification

A deterministic stdin/stdout CLI for team performance data. Every command is one line.
Blank lines are ignored; `EXIT` and `QUIT` terminate with status 0. Errors print one
`ERR <CODE>` line and never alter state (except a completed mutation).

## Commands

- `REGISTER id=<id> name=<name>` creates a team. IDs and names use 1-16 / 1-24
  alphanumeric, `-`, or `_` characters. Duplicate IDs are `ERR DUP`.
- `RECORD team=<id> goals=<0..99> assists=<0..99> shots=<0..999> possession=<0..100>`
  appends a game. Goals may not exceed shots (`ERR CONFLICT`). Game IDs are per-team,
  monotonic, and never reused (`game=1,2,...`).
- `UPDATE team=<id> game=<gid> field=<goals|assists|shots|possession> value=<n>`
  mutates one field, then rechecks all invariants.
- `REMOVE team=<id> game=<gid>` deletes a game. Its game ID is not reused.
- `ROLLBACK steps=<n>` restores the registry snapshot taken before each of the last
  `n` successful mutations. Rollbacks are not themselves journaled.
- `REPORT [team=<id>]` prints all teams (ID order) or one detailed aggregate line.
- `RANK metric=<score|goals|assists|shots|possession|accuracy> [top=<1..100>]
  [min_games=<0..999>] [min_possession=<0..100>]` ranks teams descending by the
  metric, then score, then ascending team ID. Filters are inclusive.

## Exact aggregate arithmetic

For `n` games and totals `G,A,S,P`:
`goals_avg=100*G/n`, `assists_avg=100*A/n`, `shots_avg=100*S/n`,
`possession_avg=P/n`, `accuracy_bp=(10000*G/S if S>0 else 0)`.
Score (capped 0..10000) is
`possession_avg*55 + accuracy_bp*2/5 + goals_avg*3 + assists_avg*2 + shots_avg/5`
using non-negative integer floor division. Grades: ELITE >=7000, STRONG >=5000,
SOLID >=3000, DEVELOPING >=1500, otherwise WEAK. Trend compares the newest game
score with the integer mean of earlier game scores. Insight priority:
NO_SHOTS, FINISHING, POSSESSION, ATTACK, BALANCED.

All divisions are non-negative floor operations. Invalid syntax, keys, types, ranges,
missing entities, and empty rollbacks produce `ERR` with exit status 0.
