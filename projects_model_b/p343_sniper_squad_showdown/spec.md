# Sniper Squad Showdown — CLI Engine Spec (Model B)

Deterministic covert-mission sniper squad simulation. Pure stdin -> stdout.
Blank lines are ignored. `EXIT` / `QUIT` / EOF terminate with status 0.
Every invalid line prints `ERR <CODE>` and keeps state untouched.

## Domain model
Operative record:
- `id` : squad identifier string (alnum/underscore, 2..20 chars)
- `rifle` : one of `M24`, `AWM`, `SR25`, `TAC50`
- `skill` : integer 1..100 (marksmanship, integer scale)
- `stealth` : integer 0..100
- `range` : integer metres, 100..2000
- `status` : `READY` | `DEPLOYED` | `KIA`
- `shots`, `hits`, `score` : counters (score in scaled integer points)

Mission score for a hit: `points = (skill * 40) + (range / 25) + rifleBonus`
with `skill*40` capped at 4000, rifleBonus M24=100, AWM=250, SR25=150, TAC50=400.
All arithmetic is non-negative integer floor division only.

## Commands (6-9)
1. `ENLIST id=<id> rifle=<R> skill=<n> stealth=<n> range=<n>` -> `OK ENLIST <id>`
   Errors: `ERR BAD_ARG` (arity/format/range), `ERR DUP_ID`, `ERR UNKNOWN_RIFLE`
2. `LOADOUT id=<id> rifle=<R> [skill=<n>] [stealth=<n>] [range=<n>]` -> `OK LOADOUT <id>`
   Only permitted while status READY. Errors: `ERR NOT_FOUND`, `ERR LOCKED`, `ERR BAD_ARG`
3. `ENGAGE id=<id> distance=<n>` -> `OK ENGAGE <id> hit=<0|1> points=<n> total=<n>`
   distance 50..2500. Hit predicate is fully deterministic:
   `effective = skill - ((distance - range) / 8)` (floor div on absolute delta,
   subtracted with explicit sign handling); hit iff `effective >= 35` and `stealth >= 20`.
   A miss adds `0` points but still increments `shots`. Hits increment `hits`.
   Sets status DEPLOYED. Errors: `ERR NOT_FOUND`, `ERR KIA`, `ERR BAD_ARG`
4. `STANDDOWN id=<id>` -> `OK STANDDOWN <id> shots=<n> hits=<n>`
   DEPLOYED -> READY. Errors: `ERR NOT_FOUND`, `ERR NOT_DEPLOYED`
5. `REPLAY steps=<n>` -> replays last `n` journal entries: `HIST <seq> <cmd> <arg>` lines
   then `OK REPLAY <count>`. Errors: `ERR BAD_ARG`, `ERR EMPTY`
6. `QUERY id=<id>` -> `OK QUERY <id> rifle=<R> status=<S> shots=<n> hits=<n> score=<n>`
   Errors: `ERR NOT_FOUND`
7. `FILTER status=<S> [min_skill=<n>] [sort=skill|score|id] [limit=<n>]`
   -> `ROW <id> <status> <skill> <score>` lines then `OK FILTER <count>`
   Sorting: primary key descending for skill/score, ascending for id; tie-break by
   id ascending. Errors: `ERR BAD_ARG`
8. `STATS` -> `OK STATS total=<n> ready=<n> deployed=<n> kia=<n> shots=<n> hits=<n>
   score=<n> mean_skill=<n> median_score=<n> spread=<n> best=<id|NONE>`
   mean_skill is integer floor mean; median_score is lower-middle median (integer);
   spread = max(score) - min(score) over all operatives (0 when empty).
9. `EXIT` (also `QUIT`) -> exit 0.

## Determinism rules
- No clock, no RNG, no files, no network.
- All counters are non-negative integers; no float formatting anywhere.
- Unknown command -> `ERR UNKNOWN_CMD`.
