# Time Crisis - Model B Specification

A deterministic, stdin-to-stdout special-operations simulator. Each line is one command.
Blank lines are ignored. `EXIT` and `QUIT` terminate with status 0; EOF also exits 0.
All successful and failed commands emit text and leave process status 0. Invalid input never mutates state.

## Commands

All arguments are `key=value` tokens. Keys are lowercase, values contain no spaces.
Required keys must appear exactly once; unknown or duplicate keys produce `ERR SYNTAX`.

- `INIT id=<1..999999> call=<token> role=<assault|recon|support|heavy> zone=<token> threat=<0..100> ammo=<0..9999> medkits=<0..999>`
  Registers a unique agent. Output: `OK INIT id=<id> status=<status> score=0`.
- `ENGAGE id=<id> target=<grunt|elite|boss> shots=<1..100> power=<1..5>`
  Consumes one round per shot. Damage is `shots * power * role_multiplier` (assault 2,
  recon 1, support 1, heavy 3). Enemy hit points are grunt 8, elite 18, boss 40.
  A kill adds `hp * 10 + shots * power` score and lowers threat by 5/10/20.
  Otherwise score gains `max(1, damage // 2)`. Output records kill, damage,
  resulting score, threat and ammo.
- `RESUPPLY id=<id> ammo=<0..500> medkits=<0..50>`
  Adds supplies, capped at 9999 ammo and 999 medkits. At least one increment is required.
- `ROLLBACK steps=<1..1000>`
  Restores the registry snapshot before the last N state-changing commands.
  A missing/short journal yields `ERR EMPTY_JOURNAL`.
- `FILTER [id=..] [role=..] [status=..] [zone=..] [min_score=..] [max_score=..] [sort=score_desc|score_asc|id_asc|call_asc|threat_desc] [limit=..]`
  Read-only multi-key filter. Default sort is `score_desc`; default limit is all agents.
  Output starts with `FILTER count=<shown> matched=<found>`, then `AGENT ...` lines.
- `LEADERBOARD [limit=<0..100>]`
  Sort by score descending, kills descending, id ascending. Output aggregate mean,
  integer median and p90, then `RANK ...` lines.
- `REPORT [id=<id>]`
  With id, prints one `AGENT ...` line. Without id, prints mission-wide counts and score
  statistics derived from the registry.

## State and invariants

Agent status is derived from threat: `threat <= 24` active, `threat <= 59` alert,
otherwise critical. Threat is clamped to zero. IDs, score and counters are non-negative
integers. All arithmetic is exact integer arithmetic; means use floor division, medians
average the two central values with floor division, and p90 uses the nearest-rank index.
Sorting is deterministic with explicit ID tie-breakers.

## Errors

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR UNKNOWN_COMMAND`, `ERR DUPLICATE`, `ERR NOT_FOUND`,
`ERR NO_AMMO`, `ERR EMPTY_JOURNAL`, `ERR CAPACITY`. Errors print one line and recover
normally on the next input line.

## Module map

`lexer` token decoding, `domain` entities/status, `registry` indexed store, `ops` state
changes, `journal` snapshots/rollback, `search` filtering/sorting, `metrics` statistics,
`main` command router and loop.
