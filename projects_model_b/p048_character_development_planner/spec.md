# Character Development Planner — Model-B Spec

Pure `stdin -> stdout` line protocol. Blank lines are ignored. `EXIT`, `QUIT`
or EOF terminates with status `0`. Every reply is either `OK ...` or
`ERR <CODE>`; `ERR` lines never change the process exit code.

## Characters

Fields: `ID`, `NAME`, `ROLE`, `LVL` (1..60), `XP` (0..100000), `ATTR` (0..300),
`SKILL` (0..300) and a derived development `POOL`.

Role weight table (attribute/skill percent, sums to 100):

| role | attr | skill |
| --- | --- | --- |
| warrior | 70 | 30 |
| mage | 30 | 70 |
| rogue | 40 | 60 |
| cleric | 35 | 65 |
| ranger | 55 | 45 |

`weighted = (ATTR*attr_pct + SKILL*skill_pct) // 100`
`power    = weighted + LVL*5 + XP // 100`
`pool     = 8 + LVL*2` at registration, reduced by every successful `INVEST`.

Tier bands on `power` (checked downward): `legend` >= 150, `elite` >= 100,
`veteran` >= 60, `journeyman` >= 30, else `novice`.

Plan paths split a step budget: `bulwark` 70/30, `arcana` 25/75,
`hybrid` 50/50. Attribute gain is `(budget * attr_pct) // 100`; skill gain is
`budget - attr_gain` (exact integer partition).

## Commands

- `REGISTER ID=<id> NAME=<name> ROLE=<role> LVL=<n> XP=<n> ATTR=<n> SKILL=<n>`
  `-> OK REGISTERED id=.. name=.. role=.. lvl=.. power=.. tier=.. pool=..`
- `INVEST ID=<id> STAT=<attr|skill> PTS=<n>`
  `-> OK INVEST id=.. stat=.. pts=.. attr=.. skill=.. power=.. pool=..`
  `PTS` must satisfy `1 <= PTS <= pool`.
- `PLAN ID=<id> PATH=<bulwark|arcana|hybrid> STEPS=<1..6>`
  Prints `OK PLAN`, one `STEP n=.. attr=.. skill=.. power=..` per step (projected
  cumulative values) and `END PLAN steps=.. attr_total=.. skill_total=..`.
  Read-only: consumes no pool.
- `ROLLBACK ID=<id>` restores the snapshot taken before the character's latest
  successful `INVEST`. Empty journal -> `ERR EMPTY_JOURNAL`.
- `FILTER [ROLE=..] [MINLVL=..] [MAXLVL=..] [MINPOWER=..]` prints
  `OK FILTER n=..` then `ROW id=.. name=.. role=.. lvl=.. power=..` sorted by id.
- `LEADERBOARD METRIC=<power|attr|skill|level> [K=<1..20>]` prints
  `OK LEADERBOARD metric=.. n=..` then `RANK r=.. id=.. value=..`; ties break by id.
- `REPORT [ID=<id>]` — with an id prints `CHAR`, `POWER`, `TIER` lines; without
  an id prints `STAT count mean median p90 min max outliers` plus per-role
  `ROLE role=.. n=.. power_sum=..` lines sorted by role name.

## Numeric policy

All arithmetic is non-negative integer arithmetic; mean/median/p90 use floor
division. `p90` index is `((n-1)*90)//100` over the ascending power list.
`outliers` counts values with `v*100 > mean*200`.

## Error codes

`SYNTAX`, `UNKNOWN_CMD`, `ARG_MISSING`, `BAD_INT`, `RANGE`, `BAD_TEXT`,
`BAD_ROLE`, `BAD_PATH`, `BAD_STAT`, `BAD_METRIC`, `NOT_FOUND`, `DUPLICATE`,
`NO_POINTS`, `EMPTY_JOURNAL`.
