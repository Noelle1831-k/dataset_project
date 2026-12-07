# Kingdom Conquest — Behavior Contract

Deterministic, turn-based kingdom simulation. Pure `stdin` -> `stdout`, one command per
line, blank lines ignored. Command keywords are case-insensitive; all other arguments are
case-sensitive lowercase tokens. `EOF` or `QUIT` ends the program with exit code 0.
Every rejected command prints exactly one line `ERR <CODE>` and leaves state unchanged.

## State

| Field | Meaning |
| --- | --- |
| `gold`, `food`, `wood` | non-negative integer stockpiles |
| `tick` | non-negative integer turn counter |
| `farm`, `mine`, `barracks`, `wall` | building counts |
| `infantry`, `archer`, `cavalry` | unit counts |
| target table | 8 fixed territories with id, name, defense, loot, food, conquered flag |
| history | stack of up to 64 full state snapshots |

Targets: `1 Rivermoor d18 l120 f60`, `2 Stonehold d34 l260 f110`, `3 Emberfield d52 l410
f170`, `4 Northwatch d70 l540 f230`, `5 GildedPass d96 l720 f300`, `6 Ironvale d128 l940
f380`, `7 Crownspire d184 l1400 f520`, `8 SunkenReach d58 l470 f190`.

Costs are `(gold, other)`: farm `(30,20 wood)`, mine `(20,30 wood)`, barracks `(50,50
wood)`, wall `(25,40 wood)`; infantry `(10,5 food)`, archer `(15,8 food)`, cavalry `(25,12
food)`. Combat power = `3*infantry + 4*archer + 7*cavalry`. Army cap = `20 + 12*barracks`.
Wall defense = `2*wall`.

## Commands

- `INIT <gold> <food> <wood>` — reset all state (history cleared, targets freed). Values
  `0..1000000`. Prints `OK INIT gold=.. food=.. wood=.. tick=0`.
- `BUILD <farm|mine|barracks|wall> <count>` — count `1..20`; cost multiplied by count.
  Requires `gold`/`wood`. Prints `OK BUILD type=<t> count=<total> gold=.. wood=..`.
- `TRAIN <infantry|archer|cavalry> <count>` — count `1..50`; cost multiplied by count,
  and `army_total + count <= army_cap`. Prints `OK TRAIN unit=<u> count=<total> gold=..
  food=..`.
- `TICK <n>` — n `1..500`. Each tick: `tick += 1`, `gold += 4*mine + 1`, `wood += 3 +
  mine`, `food += 6*farm`, then `food -= (army_total + 3) // 4` (ceil upkeep). If food
  becomes negative, clamp to 0 and lose `(army_total + 9) // 10` units, removed from
  infantry, then archer, then cavalry. Prints `OK TICK ticks=<n> gold=.. food=.. wood=..
  army=..`.
- `RAID <target_id>` — requires army_total > 0 and an unconquered target. Victory when
  power >= defense: gain `loot` gold and target food, casualties `defense // 5`. Defeat
  when power < defense: casualties `(defense - power) // 3 + 1`. Casualties are removed
  front-to-back (infantry, archer, cavalry) and clamp at army size. Prints `OK RAID
  target=<id> result=<win|loss> casualties=<removed> gold=.. food=..`.
- `UNDO [steps]` — steps `1..64`, default 1. Restores the most recent snapshots; undoes
  `min(steps, history size)`. Empty history prints `ERR HISTORY`. Prints `OK UNDO
  steps=<restored> tick=<tick>`.
- `QUERY <RES|ARMY|BUILD|STATE>` or `QUERY TARGET <id>` — read-only projections:
  `RES gold=.. food=.. wood=..`; `ARMY infantry=.. archer=.. cavalry=.. total=.. power=..
  cap=.. defense=..`; `BUILD farm=.. mine=.. barracks=.. wall=..`; `STATE gold=.. food=..
  wood=.. tick=.. farm=.. mine=.. barracks=.. wall=.. infantry=.. archer=.. cavalry=..
  conquered=..`; `TARGET id=.. name=.. defense=.. loot=.. status=free|conquered`.
- `RANK [limit]` — limit `1..8`, default 3. Only unconquered targets, ordered by
  `score = loot*100 // (defense+1)` descending, then id ascending. Each row `RANK <pos>
  id=.. name=.. score=.. loot=.. defense=..`; no rows prints `RANK EMPTY`.
- `STATS` — `STATS tick=.. buildings=.. army=.. power=.. defense=.. gold=.. food=.. wood=..
  conquered=.. mean_def=.. median_def=..`. Mean/median use integer floor of free target
  defenses; median is the lower median; both are 0 when everything is conquered.

## Errors

`ERR SYNTAX` unknown command / wrong arity / non-numeric token. `ERR ARG` out-of-range
number or unknown build/unit/query token. `ERR STATE` game command before `INIT`.
`ERR RES` insufficient stockpile. `ERR CAP` army cap exceeded. `ERR ID` unknown target id.
`ERR CONQUERED` target already conquered. `ERR ARMY` raid with no units. `ERR HISTORY`
undo with no snapshots.
