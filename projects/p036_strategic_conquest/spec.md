# Strategic Conquest — deterministic CLI specification

Pure stdin -> stdout engine. One command per line, blanks ignored, `QUIT` or EOF exits 0.
Every successful mutation prints one `OK` line (plus detail lines where specified);
every failure prints exactly one `ERR <CODE>` line and leaves state untouched.

## State

* `INIT <n>`: 1 <= n <= 200. Builds `n` territories `T1..Tn`. Re-INIT clears state + history.
  * terrain code `c = (i*13 + 5) % 100` for 0-based `i`: `c<40` PLAIN, `c<65` FOREST,
    `c<82` HILL, `c<94` MOUNTAIN, else WATER.
  * troops `4 + (i*11 + 7) % 23`, income `2 + (i*3 + 1) % 7`, defense
    PLAIN 0, FOREST 1, HILL 2, MOUNTAIN 4, WATER 0.
  * neighbours: `(i+1)%n`, `(i-1+n)%n`, `(i*3+1)%n`, all distinct from `i`, for `n >= 2`.
  * output `OK INIT <n>`
* Empires are created implicitly by the first successful `CLAIM`, starting with `gold = 20`.
  Names are 1..15 chars of `[A-Za-z0-9_]`.
* `tick` starts at 0. Troops are always capped at 999.

## Commands

`INIT <n>` — `ERR RANGE` if n outside 1..200, `ERR ARG` if not an integer, `ERR SYNTAX` otherwise.

`CLAIM <empire> <tid> <troops>` — requires INIT. Order of checks:
SYNTAX (token count), ARG (bad name), ARG (bad integer), INIT, TERR (tid outside 1..n),
RANGE (troops outside 1..99), TERRAIN (water), OWNED (owner not neutral), GOLD.
Cost `= troops + 2*defense`. On success owner is set, troops stored, cost paid.
Output `OK CLAIM <empire> T<tid> cost=<cost> gold=<gold> troops=<troops>`.

`MOVE <empire> <from> <to> <troops>` — requires INIT, EMPIRE must exist. Order:
SYNTAX, ARG, ARG, INIT, EMPIRE, TERR(from), TERR(to), OWNER (from owner != empire),
TROOPS (troops < 1 or > troops on `from`), ADJ (from == to or not adjacent),
TERRAIN (target water). Then:
* neutral target: owner set, target troops `= troops`, source `-= troops`,
  `OK MOVE <empire> T<from> T<to> kind=OCCUPY troops=<troops>`
* same owner: target `+= troops` (capped), source `-= troops`,
  `OK MOVE <empire> T<from> T<to> kind=REINFORCE troops=<troops>`
* enemy target: `def = to.troops + 2*to.defense`;
  if `troops > def`: WIN, target owner taken, target troops `= troops - def`, source `-= troops`,
  `OK COMBAT <empire> T<from> T<to> result=WIN survivors=<survivors>`
  else: LOSE, source `-= troops`, target troops `= max(1, to.troops - troops/2)`,
  `OK COMBAT <empire> T<from> T<to> result=LOSE defender=<target troops>`

`TICK <k>` — requires INIT, `1 <= k <= 500`, else RANGE. Repeats k times: snapshot, then for
every empire `gold += sum(income of owned)` and every owned territory
`troops = min(999, troops + 1 + income/3)`; finally `tick += 1`.
Output `OK TICK turns=<k> tick=<tick>`.

`UNDO <k>` — `1 <= k <= 500` else RANGE; `ERR UNDO` if fewer than k snapshots.
Pops k snapshots (state changes, including single tick steps) and restores them.
Output `OK UNDO steps=<k> tick=<tick>`.

`QUERY EMPIRE <name>` — `EMPIRE <name> gold=<g> terr=<c> troops=<sum>` then one
`T <tid> <terrain> <troops> <income>` line per owned territory in ascending id.
`ERR EMPIRE` for unknown names. Zero territories prints only the header.
`QUERY TERR <tid>` — `TERR <tid> <terrain> <owner|neutral> <troops> <income> <def> adj=<cnt>`.
`QUERY MAP` — `MAP terr=<n> owned=<o> neutral=<x> water=<w>` then
`T <tid> <terrain> <owner|neutral> <troops>` for every territory. `ERR ARG` otherwise.

`RANK` — `RANK <count>` then `R <pos> <name> <terr> <troops> <gold>`, sorted by
territories desc, troops desc, gold desc, name asc (ASCII).

`STATS` — `STATS terr=<n> owned=<o> neutral=<x> water=<w> troops=<sum> avg=<sum/n>
median=<m> min=<mn> max=<mx> gold=<sum>` then five
`TERRAIN <NAME> <count> <troops>` lines (PLAIN, FOREST, HILL, MOUNTAIN, WATER).
Median is the lower median `sorted[(n-1)/2]`.

`QUIT` — no output, exit 0. Unknown commands print `ERR SYNTAX`.
