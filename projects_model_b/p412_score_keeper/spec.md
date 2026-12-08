# Score Keeper (Model-B)

## Protocol

The engine reads whitespace-separated commands from standard input. Blank lines
are ignored. Every argument after the command has the form `key=value`. Keys are
case-insensitive; values are preserved where they are textual. Invalid input
prints one `ERR <CODE>` line and leaves the state unchanged. The process always
ends with status 0 on EOF, `EXIT`, or `QUIT`.

Entity fields are `team`, `score`, `ticks`, `updates`. A team starts at score 0,
ticks 0, updates 0. Names contain 1..16 letters, digits, `_`, or `-` and start
with a letter or digit. At most 64 teams are registered.

## Commands

- `REGISTER team=<id>` creates a team; duplicate names and full capacity fail.
- `UPDATE team=<id> delta=<int> ticks=<int>` applies a correction and playing
  time. `delta` is -1000..1000, `ticks` is 0..1000. The resulting score must be
  0..1000000 and cumulative ticks at most 1000000. A successful update is
  journaled.
- `ROLLBACK steps=<int>` restores the last `steps` successful updates (0..100).
  It fails with `ERR EMPTY history=<n>` when fewer updates are available.
- `FILTER [min_score=<int>] [max_score=<int>] [sort=name|score|ticks]
  [order=asc|desc] [limit=<int>]` lists matching teams. Defaults are 0, 1000000,
  name, asc, 64. Ties always resolve by team name ascending.
- `LEADERBOARD [top=<int>]` ranks by score descending, ticks descending, then
  name ascending. `top` is 1..64 and defaults to 3.
- `REPORT` prints integer aggregate statistics over all registered teams.
- `EXIT` / `QUIT` terminates; extra arguments produce `ERR SYNTAX` and do not
  terminate.

## Output

`REGISTER` prints `OK REGISTER team=<id>`. `UPDATE` prints
`OK UPDATE team=<id> score=<n> ticks=<n>`. `ROLLBACK` prints
`OK ROLLBACK restored=<n> history=<n>`. `FILTER` prints one `TEAM ...` line per
match, followed by `FILTER count=<n>`. `LEADERBOARD` prints `RANK ...` lines and
`LEADERBOARD count=<n>`. `REPORT` prints one `REPORT ...` line containing
`teams`, `updates`, `score_sum`, `score_mean`, `score_median`, `score_p90`,
`ticks_sum`, `ticks_mean`, `spread`, and `history`. All division is non-negative
integer floor division; median is the lower median and p90 uses nearest rank.

## Errors

`ERR SYNTAX` (malformed line), `ERR ARG` (bad command argument), `ERR DOMAIN`
(domain invariant violation), `ERR NOT_FOUND team=<id>`, `ERR EMPTY history=<n>`,
and `ERR LIMIT` (capacity or history exhausted). All are single deterministic
lines and never change state.
