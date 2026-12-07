# Kingdom Chronicles — CLI Specification

Deterministic, tick-based strategy engine. Reads lines from stdin, writes lines to
stdout, exits 0 on `QUIT` or EOF. Blank lines are ignored. Every integer is exact;
no floating point appears anywhere in the protocol.

Tokens are whitespace separated. The command word is case insensitive and keyword
arguments (`farm`, `infantry`, `agriculture`, ...) are lower-cased before matching.
Identifiers match `[A-Za-z][A-Za-z0-9_]{0,15}`.

## Commands

`INIT <kid> <gold> <food> <wood> <stone>` — found a kingdom. Resources are
`0..999999`. Duplicate id -> `ERR DUP_ID`. Output `OK INIT <kid>`.

`BUILD <kid> <building> <qty>` — building in `farm mine lumberyard barracks wall`,
qty in `1..20`, each building capped at 20 total.

`RESEARCH <kid> <tech>` — tech in `agriculture metallurgy logistics`, level
`0..5`. Cost is `20*(level+1)` gold and `10*(level+1)` stone.

`RECRUIT <kid> <unit> <qty>` — unit in `infantry archer cavalry`, qty `1..100`.
Cavalry needs at least one barracks. Army is capped by
`20 + 10*barracks + 5*walls + 5*logistics`.

`ATTACK <aid> <did> <inf> <arc> <cav>` — commit units. Attacker power is
`(3*inf + 4*arc + 6*cav) * (100 + 5*metallurgy) // 100`; defender power is
`(2*inf + 3*arc + 5*cav + 4*walls + 2*territory) * (100 + 5*metallurgy) // 100`.
The attacker wins only when `ap > dp`. Captured territory is
`ap // (dp + 1)` clamped to `1..territory-1`; loot is a matching fraction of the
defender stores and army.

`TICK <n>` — advance `1..50` turns. A kingdom explores on every fifth turn:
`turn % 5 == 0` adds one territory (capped at 25). Each turn every kingdom gains
`2 + 2*mines + metallurgy` gold, `3 + 4*farms + 2*agriculture` food,
`2 + 3*lumberyards` wood and `1 + 2*mines` stone (all capped at 999999), then pays
`army // 2` food upkeep. A shortfall burns stores and destroys units, emitting
`FAMINE <kid> lost=<n>`.

`UNDO` — restore the snapshot taken before the most recent state change.

`QUERY <kid>` / `QUERY LIST` / `QUERY RANK <k>` / `QUERY STATS` — reports.

`QUIT` — exit 0.

## Errors

`ERR <CODE>` on stdout with exit code 0. Codes: `BAD_SYNTAX`, `BAD_ARG`,
`ARG_RANGE`, `UNKNOWN_CMD`, `DUP_ID`, `NO_KINGDOM`, `BAD_BUILDING`, `BAD_UNIT`,
`BAD_TECH`, `INSUFFICIENT`, `CAPACITY`, `MAXED`, `NO_BARRACKS`, `UNITS`,
`SAME_KINGDOM`, `EMPTY_HISTORY`.

## Scoring

`score = gold + food + wood + stone + 10*territory + 6*army + 8*buildings
+ 15*tech_levels`. Ranking order is score desc, territory desc, army desc, id asc.
