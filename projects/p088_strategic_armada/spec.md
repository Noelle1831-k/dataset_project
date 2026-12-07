# Strategic Armada — CLI Protocol Specification

Deterministic, integer-only, turn-based fleet command engine. Reads one command per
line from stdin, writes one or more result lines to stdout. Blank lines are ignored.
`QUIT` or EOF terminates with exit code 0. Every invalid input prints a line of the
form `ERR <CODE>` and never aborts the process.

## World model

- Sectors are addressed by integers `0..9`.
- Ship classes (fixed table):

| class   | cost | power | hull | fuel per sector |
|---------|------|-------|------|-----------------|
| SCOUT   | 100  | 12    | 20   | 1               |
| CRUISER | 250  | 30    | 45   | 2               |
| DREAD   | 600  | 70    | 90   | 4               |

- A ship id is 1..8 alphanumeric characters, unique across the fleet.
- `power` is capped at 400 by `UPGRADE`.
- State is reset by `INIT`; every other command before a successful `INIT` yields
  `ERR INIT`.

## Commands

### `INIT <credits> <fuel>`
Clears the fleet, the undo stack and the destroyed counter, then sets resources.
`credits` and `fuel` are integers in `0..1000000`.
Output: `OK INIT ships=0 credits=<c> fuel=<f>`

### `BUILD <id> <class> <sector>`
Creates a ship at the class base power/hull in the given sector and charges the
class cost. Output: `OK BUILD <id> <CLASS> power=<p> hull=<h> sector=<s> credits=<c>`

### `UPGRADE <id> <points>`
`points` in `1..10`. Cost is `points * 40` credits. Power grows by `points * 3`
(capped at 400 -> `ERR CAP`), hull grows by `points * 2`.
Output: `OK UPGRADE <id> power=<p> hull=<h> credits=<c>`

### `MOVE <id> <sector>`
Distance is `abs(sector - ship.sector)`; fuel cost is `distance * class fuel rate`.
A zero distance is rejected with `ERR SAME`.
Output: `OK MOVE <id> sector=<s> fuel=<f>`

### `ENGAGE <attacker> <defender>`
Both ships must exist, be distinct and share a sector.
`dmg = (a.power + a.upgrades * 3) // 2 + 1`
`counter = (d.power + d.upgrades * 2) // 2 + 1`
The defender loses `dmg` hull, the attacker loses `counter` hull. A ship at hull
`<= 0` is removed and counted in `destroyed`. When the defender is destroyed the
attacker earns `d.power * 2` credits.
Status: `WIN` (defender only), `MUTUAL` (both), `LOSS` (attacker only), `HIT` (neither).
Output: `OK ENGAGE dmg=<d> counter=<c> status=<ST>`

### `UNDO`
Restores the snapshot taken before the most recent successful state mutation.
Output: `OK UNDO <COMMAND>` or `ERR EMPTY` when the stack is empty.

### `QUERY <sector|*>`
Lists matching ships in ascending id order.
Output header `OK QUERY <arg> n=<count>` followed by
`SHIP <id> <CLASS> power=<p> hull=<h>` per ship.

### `RANK [k]`
Score is `power * 10 + hull * 3 + upgrades * 7`. Ordering is score descending,
then id ascending. `k` defaults to 5 and is clamped to `1..20`.
Output header `OK RANK n=<count>` followed by `R <rank> <id> <score>`.

### `STATS`
`power_total`, `hull_total`, integer `mean_power` (`total // ships`), integer
`median_power`, `top_sector` (most ships, smallest sector on ties, `-1` when empty).
Output:
`OK STATS ships=<n> credits=<c> fuel=<f> power_total=<p> hull_total=<h> mean_power=<m> median_power=<md> top_sector=<t> destroyed=<d>`

## Error codes

`ERR SYNTAX`, `ERR ARGS`, `ERR RANGE`, `ERR INIT`, `ERR DUPLICATE`, `ERR CLASS`,
`ERR MISSING`, `ERR CREDITS`, `ERR FUEL`, `ERR SAME`, `ERR SECTOR`, `ERR SELF`,
`ERR CAP`, `ERR EMPTY`. All errors exit with code 0 at end of stream.
