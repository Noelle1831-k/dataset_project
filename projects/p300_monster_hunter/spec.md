# Monster Hunter — CLI Engine Spec

Line protocol on stdin, one response block per command on stdout. Blank lines
are ignored, `EOF` or `QUIT` terminate with exit code 0. All numbers are
integers; no floating point arithmetic is performed anywhere.

## State

`roster`: dense list of monsters `{id, zone, threat, hp, reward, status}`.
`status`: 0 = active, 1 = hunted, 2 = escaped (escaped monsters are removed
from the roster, only the counter remains). `capacity` bounds roster size.
`total_reward`, `total_damage`, `tracks`, `hunted`, `escaped`, `undos` are
running counters. `history` holds up to 128 full-state snapshots.

## Commands

- `INIT <cap>` — reset everything; cap in 1..128. Reply `OK INIT <cap>`.
- `ADD <id> <zone> <threat> <hp> <reward>` — id 1..1000000, zone 1..9,
  threat 1..5, hp 1..100000, reward 0..1000000. Reply `OK ADD <id>`.
- `TRACK <id>` — increment tracking counters on an active monster.
  Reply `OK TRACK <id> <monster_tracks>`.
- `STRIKE <id> <damage>` — damage 1..100000; applied damage is clamped to
  remaining hp. Reply `HIT <id> <remaining_hp> <bounty>`; bounty is
  `reward + threat*100` when the monster drops to 0 hp, else 0.
- `ESCAPE <id>` — active monster leaves the roster and the escape counter
  grows. Reply `OK ESCAPE <id>`.
- `UNDO <k>` — roll back up to k recorded transitions (k 0..128).
  Reply `OK UNDO <popped>`.
- `QUERY <zone> <minThreat>` — zone 0 means every zone; minThreat 0..5.
  Reply `COUNT <n>` then `M <id> <zone> <threat> <hp> <reward>` for active
  monsters ordered by threat desc, hp asc, id asc.
- `RANK <k>` — k 1..128. Reply `TOP <n>` then `R <pos> <id> <bounty> <threat>`
  over hunted monsters, ordered by bounty desc, threat desc, id asc.
- `STATS` — one line:
  `STATS active=<a> hunted=<h> escaped=<e> reward=<r> damage=<d>
  tracks=<t> undos=<u> avg_hp=<x> median_bounty=<m> max_threat=<z>`
  where avg_hp is floor(total active hp / active count) and median_bounty is
  the integer median of hunted bounties.

## Errors

`ERR ARGS` (arity/type), `ERR RANGE` (domain), `ERR DUP` (duplicate id),
`ERR FULL` (roster at capacity), `ERR NOT_FOUND`, `ERR STATE` (not active),
`ERR NOINIT` (command before INIT), `ERR UNKNOWN`. Errors never change state
and the process keeps running with exit code 0.

## Check order

Arity/type first, then domain ranges, then duplicate, then capacity, then
lookup, then status. `UNDO` snapshots are pushed only after every validation
passes, so failed commands are never undoable.
