# p251 Travel Planner — CLI spec

Line protocol on stdin/stdout. Blank lines ignored, `QUIT` or EOF exits 0.
Every reply is one or more lines; invalid input replies `ERR <CODE>` and the
engine keeps running.

## Commands

- `ADD id src dst mode dist cost mins traffic` — create a travel leg.
  mode in `WALK|BUS|TRAIN|FLY`; dist 1..100000 km; cost 0..100000000 cents;
  mins 1..1000000; traffic 0..10000 basis points. Reply `OK ADD <id>`.
- `UPD id FIELD value` — FIELD in `MODE|DIST|COST|MINS|TRAFFIC`.
  Reply `OK UPD <id>`.
- `DEL id` — remove a leg, reply `OK DEL <id>`.
- `PLAN src dst budget pref` — best itinerary, pref in `FAST|CHEAP|BAL`.
  Reply `OK <mins> <cost> <score> <nodes> <legids>` where nodes is
  `src>dst` or `src>hub>dst`, legids are comma separated.
- `RANK src dst budget pref k` — top-k itineraries: `OK <count>` then
  `<rank> <mins> <cost> <score> <nodes> <legids>` per line, k 1..10.
- `LIST` or `LIST MODE <mode>` / `LIST FROM <node>` / `LIST TO <node>` —
  `OK <count>` then `<id> <src> <dst> <mode> <dist> <cost> <mins> <traffic>`.
- `STATS` — count/totals/median/mean/per-mode counts then `OK STATS`.
- `UNDO` — revert the most recent ADD/UPD/DEL, `OK UNDO <op> <id>`.

## Semantics

Effective minutes of a leg: `mins * (10000 + traffic) // 10000`.
Itineraries use one leg or two connecting legs (one transfer).
Score uses preference weights: FAST (1000 per min, 1 per dollar),
CHEAP (1 per min, 1000 per dollar), BAL (100 per min, 10 per dollar),
with dollars = cost // 100. Ranking order: score, mins, cost, node path,
all ascending; generation order breaks fully equal keys.
