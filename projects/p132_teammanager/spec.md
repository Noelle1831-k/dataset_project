# TeamManager — Deterministic Team Management Engine

Turn-based, integer-only simulation of a sports club manager. All money is in
integer cents, all ratings are integers, and every decision is deterministic:
no clock, no randomness, no files.

## Commands (one per line, blank lines ignored, EOF or `QUIT` exits 0)

* `INIT <budget> <roster_limit>` — reset the club. budget `0..100000000`,
  roster_limit `1..30`. Clears players, undo history, tick, points, record.
* `SIGN <id> <role> <skill> <salary>` — sign a player. `role` is one of
  `gk|def|mid|fwd`, skill `1..99`, salary `1..100000` cents per tick.
  Signing fee is `salary * 3`, paid from the budget. Fatigue starts at 0.
* `TRAIN <id> <delta>` — raise a player's skill by `delta` (`1..20`) at a cost
  of `delta * 250` cents; fatigue grows by `2 * delta` (capped at 100).
  Skill may never exceed 99.
* `RELEASE <id>` — release a player and recover `salary / 2` cents.
* `MATCH <opponent>` — simulate one match against opponent strength
  `1..100`. Team power is the sum of player power, where
  `power = skill * role_weight * (100 - fatigue) / 100` (integer floor) and
  role weights are `gk=1, def=2, mid=3, fwd=4`. Opponent power is
  `opponent * 10`. Win/draw/loss awards points (3/1/0) and gate receipts
  (`4000 + diff * 5` on a win, `1500` on a draw, `400` on a loss). Each match
  advances the tick by one and adds 10 fatigue to every player (capped 100).
* `UNDO` — restore the exact state before the most recent successful mutating
  command (INIT/SIGN/TRAIN/RELEASE/MATCH). History depth is 100.
* `QUERY all` | `QUERY role <role>` | `QUERY min <skill>` | `QUERY top <k>` —
  list players. `top` ranks by power desc, skill desc, id asc.
* `STATS` — aggregate totals, integer means, maximum skill, team power and
  role counts.
* `STATE` — one-line club header plus a player dump.

## Output protocol

Success lines start with `OK`; query blocks end with `END <count>`; every
invalid command prints `ERR <CODE>` on stdout and the process keeps running
with exit code 0. Error codes: `ERR CMD`, `ERR ARG`, `ERR STATE`, `ERR DUP_ID`,
`ERR ROSTER_FULL`, `ERR BUDGET`, `ERR NO_PLAYER`, `ERR SKILL_MAX`,
`ERR LINEUP`, `ERR NO_UNDO`.

A starting lineup needs at least three signed players.
