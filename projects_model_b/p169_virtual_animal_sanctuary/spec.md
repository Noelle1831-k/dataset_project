# Virtual Animal Sanctuary — Model-B Spec

Pure `stdin` -> `stdout` line protocol. Blank lines are ignored. `EXIT` / `QUIT`
stop the engine with exit code `0`. Every invalid request prints exactly one
`ERR <CODE>` line and the engine keeps running.

## Commands

| Command | Arguments | Meaning |
| --- | --- | --- |
| `RESCUE` | `id=<slug> species=<sp> habitat=<hp> health=<0..100>` | admit a resident; intake wellness is `health*3/5` |
| `CARE` | `id=<slug> kind=<feed\|heal\|enrich> units=<1..9>` | raise wellness/health with saturation at 100 |
| `RELEASE` | `id=<slug>` | release an active resident whose wellness is `>= 80` |
| `ROLLBACK` | `steps=<1..512>` | restore the last N pre-mutation snapshots |
| `FILTER` | optional `species= habitat= status= min_wellness=` | list residents sorted by id |
| `LEADERBOARD` | `top=<1..50>` | rank by `wellness*10+health` desc, id asc |
| `STATS` | none | rollup: counts, mean, median, p90, outliers, conservation |

Species: `owl fox otter turtle bear`. Habitats: `aviary wetland forest burrow`.
Habitat capacity: aviary 4, wetland 6, forest 5, burrow 3 (active residents only).
Status: `active` until released. Care on a released resident is `ERR STATE`.

## Determinism

All arithmetic is exact integer arithmetic. Wellness gains: feed `+4/+1`,
heal `+2/+6`, enrich `+7/+0` per unit, both stats capped at 100. Conservation is
`released*10000//total` basis points (0 when the sanctuary is empty). Mean is
floor division; median of an even cohort is the floor average of the two
middles; p90 index is `(n-1)*90//100`. Outlier band is `>= 20` from the mean.

## Error codes

`SYNTAX` (bad token/key/duplicate/missing arg), `UNKNOWN` (unknown command),
`ARG` (bad type/range/choice/id shape), `DUP` (resident already exists),
`NOTFOUND`, `CAPACITY` (habitat full), `STATE` (illegal transition),
`EMPTY` (rollback deeper than the journal).

## Output shapes

`OK RESCUE ...`, `OK CARE ...`, `OK RELEASE ...`, `OK ROLLBACK steps= depth=`,
`OK FILTER count=N` + `ROW ...`, `OK LEADERBOARD count=N` + `ROW ...`, `OK STATS ...`.
