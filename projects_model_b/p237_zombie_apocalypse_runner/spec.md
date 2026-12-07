# Zombie Apocalypse Runner — Model-B CLI Spec

Deterministic tick simulation. Pure `stdin` -> `stdout`, exit `0`, blank lines ignored,
`EXIT`/`QUIT`/EOF terminate.

## Grammar
```
DEPLOY runner=<id> class=<TRACEUR|GUNNER|MEDIC|SCAV> pace=<1..10> health=<1..100>
TICK n=<1..200>
RESTOCK runner=<id> units=<1..100>
ENGAGE runner=<id> zombies=<1..40>
ROLLBACK steps=<1..32>
FILTER [class=<>] [status=ACTIVE|DOWNED|EXTRACTED] [min_dist=0..100000] [min_score=0..1000000] [top=1..10]
REPORT [top=1..10, default 5]
INSPECT runner=<id>
EXIT | QUIT
```
`<id>`: `[a-z][a-z0-9_-]*`, length 1..16. Command names are case-insensitive;
keys and values are case-sensitive except class/status words (upper case only).
Unknown command -> `ERR UNKNOWN_COMMAND`; malformed `k=v` / duplicated key / trailing token -> `ERR SYNTAX`;
key outside the command schema -> `ERR UNKNOWN_KEY`; missing required key -> `ERR MISSING_ARG`;
non-numeric / out-of-range value -> `ERR BAD_ARG`.

## Domain constants
```
SAFE_DISTANCE = 240   HEALTH_CAP = 100   STAMINA_CAP = 64   SUPPLY_CAP = 999
profile: TRACEUR pace+2 evade3 weapon0 supply0
         GUNNER  pace+0 evade1 weapon3 supply0
         MEDIC   pace+1 evade2 weapon1 supply0
         SCAV    pace+1 evade2 weapon0 supply2
```
Deploy: `stamina = min(64, 24 + 2*pace)`, `supplies = 4 + profile.supply`, `distance=0`, `kills=0`.
Status: `health<=0` -> DOWNED (health and stamina forced 0); else `distance>=240` -> EXTRACTED; else ACTIVE.

## Score
`distance*2 + kills*25 + supplies*3 + health`, `+300` if EXTRACTED, integer-halved if DOWNED (`//2`).

## Tick (global counter += 1, runners in registration order)
Skip non-ACTIVE runners. `cost = 1 + (pace>=7)`, `stamina = max(0, stamina-cost)`;
`gain = pace + profile.pace`, halved (`//2`) when `stamina<=0`; `distance += gain`;
`evade = profile.evade + (stamina>0)`; `pressure = distance//60 + tick//3 + 1`;
`pressure>evade` -> `health -= (pressure-evade)*2`; MEDIC heals `+3` (cap 100) when `tick%5==0`;
SCAV gains `+2` supplies when `tick%3==0`; every `tick%4==0` gains `+1` supply (cap 999).
Refresh status+score after each runner.

## Ops
`RESTOCK`: NOT_FOUND if absent, NOT_ACTIVE if DOWNED, else `supplies=min(999,supplies+units)`.
`ENGAGE`: absent -> NOT_FOUND, non-ACTIVE -> NOT_ACTIVE, `supplies<1` -> NO_SUPPLIES;
`attack = 4 + profile.weapon + pace + stamina//6`, `kills=min(zombies, attack)`,
`damage=(zombies-kills)*3`, `health-=damage`, refresh.
All mutating commands (DEPLOY/TICK/RESTOCK/ENGAGE) push the pre-state snapshot onto the journal
(limit 32). `ROLLBACK steps=n`: if `n>len(journal)` -> `ROLLBACK_RANGE`, else pop n snapshots
and restore the last popped one (tick counter included).

## Outputs
```
DEPLOY runner=<id> class=<C> pace=<p> health=<h> score=<s>
TICK tick=<t> active=<a> downed=<d> extracted=<x>
RESTOCK runner=<id> supplies=<s> score=<s>
ENGAGE runner=<id> kills=<k> damage=<d> health=<h> status=<S> score=<s>
ROLLBACK steps=<n> tick=<t> runners=<c>
FILTER runner=<id> class=<C> status=<S> dist=<d> score=<s>   (one per hit, sorted dist desc, score desc, id asc)
TOTAL matches=<n>
REPORT total=<n> active=<a> downed=<d> extracted=<x>
STATS distance_total=<n> distance_avg=<n//n> distance_median=<lower-middle avg> distance_p90=<sorted[(9*(n-1))//10]> kills_total=<k> supplies_total=<s> score_total=<s> best_score=<b>
LEADERBOARD rank=<r> runner=<id> score=<s> dist=<d> kills=<k>   (top-K, score desc, dist desc, kills desc, id asc)
INSPECT runner=<id> class=<C> status=<S> pace=<p> health=<h> stamina=<st> supplies=<sp> dist=<d> kills=<k> score=<s> alert=<LOW|OK>
```
`alert=LOW` when health <= 25 else `OK`. Empty registry: REPORT zeros, STATS zeros, no LEADERBOARD lines.
All invalid input prints `ERR <CODE>` and exits `0` at EOF.
