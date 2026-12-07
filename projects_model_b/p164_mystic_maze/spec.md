# Mystic Maze — Model-B CLI Spec

Pure `stdin` -> `stdout`. One command per line, `key=value` arguments, blank lines
ignored, `EXIT`/`QUIT` or EOF terminate with status 0. Every rejected command
prints exactly `ERR <CODE>` and keeps the process alive.

## Grid

Rooms form a 10x10 grid; `cell = floor * 10 + room` (`0..99`). Moves that leave
the grid are rejected with `ERR WALL` and leave state untouched.

## Commands

- `REGISTER id=<name> hp=<1..999> power=<1..999> armor=<0..999> [cell=<0..99>]`
  -> `OK REGISTER id=<id> cell=<c> hp=<h>`; duplicate ids yield `ERR DUP_ID`.
- `MOVE id=<name> dir=<N|S|E|W> steps=<1..9>`
  -> `OK MOVE id=<id> cell=<c> floor=<f> room=<r>`
- `ENGAGE id=<name> threat=<1..99> kind=<goblin|wraith|golem>`
  damage = `threat * mult_bp // 10000 - armor`, floored at 1, where
  goblin=10000, wraith=12500, golem=15000 basis points.
  -> `OK ENGAGE id=<id> damage=<d> hp=<h> kills=<k> score=<s> status=<state>`
- `UPGRADE id=<name> power=<0..50> armor=<0..50>` (sum >= 1), cost = `3*power + 2*armor`
  -> `OK UPGRADE id=<id> power=<p> armor=<a> score=<s>`
- `FILTER kind=<active|fallen|all> min_score=<0..100000>`
  -> summary line `FILTER count=<n> avg_score=<avg> median_score=<med> max_score=<max>`
  followed by `HERO ...` lines ordered by score desc, kills desc, id asc.
- `SCORE top=<1..10>`
  -> `LEADERBOARD count=<taken> top=<requested>` plus `RANK n=<i> ...` lines.
- `ROLLBACK steps=<1..20>`
  -> `OK ROLLBACK steps=<n> heroes=<count>` restoring the state before the
  n-th most recent mutation; deeper requests yield `ERR NO_HISTORY`.

## Error codes

`SYNTAX`, `BAD_ARG`, `RANGE`, `DUP_ID`, `NO_HERO`, `HERO_FALLEN`, `WALL`,
`INSUFFICIENT`, `NO_HISTORY`. All errors use exit code 0. Integer arithmetic only:
floor division on non-negative operands, no floating point anywhere.
