# Space Colony Builder — Model-B Cohort Contract

The engine is a deterministic stdin/stdout colony simulator. Blank lines are ignored,
commands are case-insensitive, identifiers are lowercase ASCII (`[a-z][a-z0-9_]*`),
and every invalid request prints `ERR <CODE>` without mutating state.

## Commands

- `FOUND <colony_id> <planet>` — create a colony on `luna`, `mars`, or `europa`.
  Starting state: tick 0, population 20, credits 220, minerals 120, food 60, oxygen 40.
- `BUILD <colony_id> <structure>` — construct or upgrade one level of `habitat`, `farm`,
  `extractor`, `lab`, or `solar`. Levels cap at 5. Cost is the base cost multiplied by
  the next level number (credits and minerals).
- `ADVANCE <colony_id> <ticks>` — run 1..100 discrete ticks. Each tick produces resources
  from structures, consumes food and oxygen, applies shortages, then grows population
  when food and oxygen are at least 6 and capacity permits.
- `DEMOLISH <colony_id> <structure>` — remove one level and refund 50% credits and 25%
  minerals of that level's base cost.
- `STATUS <colony_id>` — canonical one-line colony report including score.
- `RANK` — top five colonies by score descending, identifier ascending on ties, followed
  by population mean and median score summary.
- `UNDO <colony_id>` — restore the most recent pre-mutation snapshot for that colony.
- `EXIT` / `QUIT` — stop with exit code 0.

## Structure yields per level per tick

| structure | credits | minerals | food | oxygen | research | capacity |
|-----------|---------|----------|------|--------|----------|----------|
| habitat   | 0       | 0        | 0    | 5      | 0        | +50      |
| farm      | 0       | 0        | 8    | 0      | 0        | 0        |
| extractor | 0       | 8 + planet bonus | 0 | 0 | 0 | 0 |
| lab       | 0       | 0        | 0    | 0      | 6        | 0        |
| solar     | 12      | 0        | 0    | 0      | 0        | 0        |

Extractor planet bonuses: luna 2, mars 3, europa 4. Passive income adds `pop // 10`
credits and `pop // 25` research each tick. Food consumption is `pop // 10`; oxygen
consumption is `pop // 12`. A negative food or oxygen balance reduces population by 2
and clamps that resource to zero. Otherwise, population grows by 2 up to capacity.

Base capacity is 80 plus 50 per habitat level. Score is
`pop*5 + credits//10 + minerals//4 + food//5 + oxygen//5 + research*3 + total_levels*20 + planet_bonus`
with planet bonuses luna 5, mars 10, europa 15.

## Error codes

`SYNTAX`, `ARG`, `DUPLICATE`, `PLANET`, `STRUCTURE`, `NOT_FOUND`, `RESOURCES`,
`MAX_LEVEL`, `EMPTY`. All are printed as `ERR <CODE>` and never terminate the session.
