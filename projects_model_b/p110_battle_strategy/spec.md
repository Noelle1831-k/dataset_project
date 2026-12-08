# Battle Strategy — CLI Contract (cohort model_b)

Pure `stdin -> stdout`. One command per line. Blank lines are ignored.
`EXIT` / `QUIT` / EOF terminate with exit status `0`. Every rejected input
prints `ERR <CODE>` and the process keeps running with exit status `0`.

## Token rules
* Tokens are whitespace separated. Every argument must look like `key=value`.
* Keys are lowercase and drawn from a fixed per-command whitelist. Unknown,
  duplicated, empty or missing keys produce `ERR SYNTAX`.
* Integers are canonical: optional leading `-`, decimal digits, no `+`,
  no leading zeroes (except plain `0`). Non-canonical text produces
  `ERR TYPE`; a canonical value outside its bound produces `ERR RANGE`.
* Enumerations are upper case; wrong spelling produces `ERR ARG`.

## Error codes
`SYNTAX` `TYPE` `ARG` `RANGE` `NOT_FOUND` `EXISTS` `STATE` `SIDE` `MORALE`
`LIMIT` `EMPTY`

`STATE` = command before `INIT`. `SIDE` = both units on one side.
`MORALE` = unit too shaken to act. `LIMIT` = unit roster full (32).
`EMPTY` = `UNDO` with an empty journal.

## Commands

### INIT zones=Z          (1..8)
Wipes the board, journal and counters. `tick` 0, ids restart at `U1`.
`OK INIT zones=Z tick=0`

### DEPLOY side=S cls=C str=N morale=M zone=Z
S in `BLUE|RED`, C in `INF|CAV|ART`, str 1..999, morale 0..100, zone 1..zones.
Appends a unit, id = `U<seq>`, seq increments. Journal snapshot taken first.
`OK DEPLOY id=U3 side=BLUE cls=ART str=140 morale=90 zone=2 tick=0`

### MOVE id=U zone=Z
Cost = 2 * |zone delta|. Requires morale >= cost. Morale in bounds, no-op
move allowed (`cost=0`).
`OK MOVE id=U1 from=1 zone=3 cost=4 morale=76`

### STRIKE atk=U def=U
Same zone or adjacent (`|dz| <= 1`), different sides, attacker morale >= 20.
`mult` = 130 when the attacker class counters the defender
(INF>ART, ART>CAV, CAV>INF), 100 for a mirror matchup, 80 otherwise.
`dmg = (atk_str * mult) // 100 + atk_morale // 10`
`ctr = dmg // 4`
Defender loses `dmg` strength, attacker loses `ctr`. Defender morale -8,
attacker morale +3 when `dmg >= 25` else -3 (all clamped 0..100).
A unit reaching 0 strength is retired (`active=0`).
`OK STRIKE atk=U1 def=U2 dmg=115 ctr=28 dstr=0 astr=72 killed=0`

### ADVANCE
`tick += 1`. Each active unit, in deployment order: strength < 25 =>
morale -1, otherwise morale +2 (clamped 0..100).
`OK ADVANCE tick=4 active=5`

### UNDO
Restores the newest snapshot (also restores `tick`, `zones`, `next_seq`).
`OK UNDO revision=2 tick=1` (`revision` = snapshots still held).

### REPORT [id=U] [side=S] [zone=Z] [top=K]
Without arguments prints the board digest:

```
REPORT tick=2 zones=4 active=3
FORCE side=BLUE units=1 str=100 morale=82
FORCE side=RED units=2 str=180 morale=70
STATS n=3 str_mean=60 str_median=90 morale_mean=76 ready=1
LEADER side=RED str=180
```

`str_mean` / `morale_mean` are integer floor means over active units,
`str_median` is `sorted[n-1)//2]` (lower median), `ready` counts units with
`morale >= 20 and str >= 25`. `LEADER` compares total strength, ties go to
BLUE, empty board prints `LEADER side=NONE str=0`.

With any filter key the output is a listing, sorted by strength descending,
morale descending, then sequence ascending:

```
UNIT id=U1 side=BLUE cls=INF str=100 morale=80 zone=1
UNIT id=U2 side=RED cls=CAV str=90 morale=64 zone=1
COUNT n=2
```

Filters combine with AND; `top=K` keeps the first K rows. An unknown `id`
is `ERR NOT_FOUND`; an empty result is simply `COUNT n=0`.
