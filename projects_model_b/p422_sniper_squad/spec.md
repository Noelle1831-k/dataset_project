# Sniper Squad — Model-B Command Contract

Pure stdin -> stdout. One response per non-blank input line. `EXIT`, `QUIT`,
or EOF exits with status 0. Every rejected line prints `ERR <CODE>` and the
session remains usable.

## Commands

- `INIT budget=<0..1000000>` starts a fresh operation. Only once per process.
- `RECRUIT id=<token> skill=<0..100> stealth=<0..100> weapon=<light|heavy>`
  adds a ready sniper when the derived cost fits the remaining budget.
- `MISSION id=<token> threat=<10..240> difficulty=<1..5> reward=<0..1000>`
  adds an open covert mission.
- `ASSIGN sniper=<id> mission=<id>` pairs a ready sniper with an open mission.
- `FIRE mission=<id>` resolves the paired shot exactly with integers.
- `REPORT [mode=summary|filter|leaderboard|query|mission ...]` inspects state.
- `ROLLBACK [steps=<1..history>]` restores a prior committed snapshot.

## Integer rules

Cost is `30 + 2*skill + stealth + (weapon == heavy ? 20 : 0)`.
Shot power is `2*skill + stealth + (weapon == light ? 10 : 18)`.
Mission target is `threat + 8*difficulty`. `power >= target` clears the
mission: budget gains `reward` and the sniper's cleared count rises. Otherwise
the mission fails: budget loses `5*difficulty`. The sniper returns to READY.

## Report forms

- Default summary: budget, counts, cleared, failed, integer mean/median/p90
  skill, elite count (skill >= 80), and success percentage.
- `mode=filter field=<skill|stealth|cleared> min=<n> max=<n>
  order=<asc|desc> limit=<1..20>` prints matching snipers.
- `mode=leaderboard field=<skill|stealth|cleared> limit=<n>` is descending
  filter-all top-K.
- `mode=query id=<sniper>` and `mode=mission id=<mission>` print one entity.

Filter order ties break by sniper id ascending. All numeric metrics use
non-negative integer floor arithmetic. Unknown/malformed arguments print
`ERR SYNTAX`; out-of-domain numbers print `ERR RANGE`; missing entities
print `ERR NOT_FOUND`. Other codes: `NO_INIT`, `STATE`, `DUP`, `BUDGET`,
`CONFLICT`, `ROLLBACK`.

## Output atoms

`OK INIT budget=N`; `OK RECRUIT id=.. cost=.. budget=..`;
`OK MISSION id=.. target=..`; `OK ASSIGN sniper=.. mission=.. power=.. target=..`;
`OK FIRE mission=.. result=SUCCESS|FAIL ...`; `OK ROLLBACK steps=.. budget=..`.

Entity line:
`SNIPER id=.. skill=.. stealth=.. weapon=.. status=READY|ASSIGNED cleared=..`
Mission line:
`MISSION id=.. threat=.. difficulty=.. reward=.. status=OPEN|ASSIGNED|CLEARED|FAILED sniper=<id|->`
