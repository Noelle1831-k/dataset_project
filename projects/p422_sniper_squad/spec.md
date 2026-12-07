# Sniper Squad — deterministic mission CLI

All arithmetic is integer-only. Blank lines are ignored; `QUIT` or EOF exits with code 0.
Every invalid line prints one `ERR <CODE>` line and never crashes.

## Rifles

| name | acc | dmg | rng |
|------|-----|-----|-----|
| M40  | 72  | 38  | 700 |
| AWM  | 88  | 62  | 1300 |
| SR25 | 61  | 29  | 550 |
| TAC50| 80  | 75  | 1600 |

## Commands

- `INIT <mission> <capacity> <base_xp>` — capacity 1..200, base_xp 0..100000, mission name 1..16 alnum/_.
- `SPAWN <id> <name> <dist> <priority> <hp>` — id 1..1000000 unique, name 1..16 alnum/_,
  dist 1..5000, priority 1..5, hp 1..500.
- `SHOT <id> <RIFLE> <wind>` — wind -20..20.
  `rangePen = dist > rng ? ((dist-rng)/50)*6 : 0` (floor division),
  `windPen = abs(wind)*2`, `hitScore = acc - rangePen - windPen + priority*4`.
  Hit when `hitScore >= 55`; `dmg = dmgBase + hitScore/10`; `score += hitScore`;
  on kill `score += 100`. Miss scores nothing.
- `UNDO` — pop the newest SPAWN or SHOT record and replay its inverse.
- `QUERY <lo> <hi>` — `COUNT n` then matching targets by dist asc, id asc:
  `<id> <name> <dist> <priority> <hp> <score>`.
- `RANK <k>` — `RANK n` then `<idx> <id> <name> <score>` by score desc, id asc.
- `STATUS <id>` — `<id> <name> <dist> <priority> <hp> <shots> <hits> <score> <ACTIVE|KILLED>`.
- `STATS` — TARGETS, ACTIVE, KILLED, SHOTS, HITS, HITRATE (basis points),
  SCORE, AVG, MEDIAN (floor of the two middles when even), BEST, XP (= base_xp + score/10).

## Error codes

`NO_INIT, ALREADY_INIT, BAD_ARGS, BAD_ID, DUP_ID, CAPACITY, NO_TARGET, BAD_RIFLE,
RANGE, DEAD_TARGET, EMPTY_STACK, UNKNOWN_CMD`

## Output shapes

`OK INIT <mission> cap=<n> xp=<n>` / `OK SPAWN <id>` /
`HIT <id> dmg=<d> hp=<h> score=<s>` / `MISS <id> score=<s>` /
`KILL <id> dmg=<d> score=<s> bonus=100` / `OK UNDO SPAWN <id>` / `OK UNDO SHOT <id>` /
`BYE`
