# Galactic Defender (Model B)

Deterministic stdin -> stdout strategy engine. One command per line, blank lines
are ignored. `EXIT` and `QUIT` stop with status 0. Invalid input prints one
`ERR <CODE>` line and keeps the session alive. All numbers are exact integers.

## Commands

* `INIT name=<galaxy>` initializes the campaign once. Galaxy id: 1..24 chars
  from letters, digits, `_`, `-`.
* `REGISTER pilot=<id> ship=<1..5>` deploys a pilot. Hull is `120 + 30*ship`.
* `SCAN sector=<id> threat=<0..300>` registers a sector. Integrity is
  `100 + 3*threat` and reward is `40 + 2*threat`.
* `ENGAGE pilot=<id> sector=<id> weapon=<1..3>` resolves one round. Weapon
  1=laser, 2=plasma, 3=rail. Attack is `25 + 8*ship + 12*weapon`; sector
  damage is `max(5, attack - threat/10)`. Counter-damage is
  `max(2, threat/15 - 2*ship)`. A sector reaching integrity 0 becomes CLEARED,
  awards one kill and its reward. Score rises by damage (and reward on clear).
* `ROLLBACK steps=<1..12>` restores that many pre-mutation snapshots.
* `INSPECT pilot=<id>` or `INSPECT sector=<id>` prints one canonical record.
* `RANK metric=<score|kills|hull> limit=<1..10>` prints ranked pilots.
* `EXIT` / `QUIT` terminates.

## State rules

`INIT` must precede every other domain command. Snapshots are captured before
REGISTER, SCAN and ENGAGE; ROLLBACK also consumes one snapshot from the history.
A DOWN pilot cannot engage. A CLEARED sector cannot be engaged. Duplicate
pilot/sector ids and duplicate command keys are rejected. Every successful
command starts with `OK`; errors are exactly `ERR SYNTAX`, `ERR BAD_ARG`,
`ERR UNKNOWN_CMD`, `ERR DUPLICATE`, `ERR NOT_FOUND`, `ERR NOT_READY`,
`ERR PILOT_DOWN` or `ERR SECTOR_CLEARED`.

Tie-breaking in RANK is metric descending, then pilot id ascending. Stats after
ranking use exact integer floor division for means and a lower median.
