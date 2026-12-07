# Mystic Maze — CLI Simulation Spec

Deterministic, tick-based maze crawl. All state lives in memory; input is one
command per line (`stdin`), output is one record per line (`stdout`). Blank lines
are ignored. `QUIT` or EOF exits `0`. Every malformed line prints `ERR <CODE>`
and never terminates the engine.

## Limits

MAX_CHAMBERS = 64 (minimum 1), MAX_HEROES = 8, MAX_HISTORY = 64 entries.
All arithmetic is exact integer arithmetic; no floating point is used.

## Maze generation (chambers are 1-indexed)

For chamber `i` in `1..n`:

- `danger = ((i * i) % 9) + 1`  (1..9)
- `loot   = ((i * 3) % 7) + 1`  (1..7)
- `item   = ["HEAL", "BLADE", "WARD"][i % 3]`
- `cleared = 0`

`INIT` also spawns hero `1` with `atk=5, def=3, hp=40` at chamber 1.

## Commands

`INIT <n>` — build maze of `n` chambers (1..64). A second INIT is `ERR STATE`.
Reply: `INIT <n> hero=1`

`SPAWN <id> <atk> <def> <hp>` — new hero (`id` 1..8, unique; `atk` 1..50,
`def` 0..50, `hp` 1..200). Position 1, score 0, alive, empty inventory.
Reply: `SPAWN <id> hp=<hp>`

`MOVE <id> <delta>` — move one chamber at a time (`delta` -63..63, not 0),
clamped to `[1, n]`. Every chamber entered that is not cleared deals trap
damage `raw = danger - def`, `dmg = raw > 0 ? (raw + 1) / 2 : 0`. Movement stops
when the hero dies. Reply: `MOVE <id> <pos> hp=<hp> alive=<0|1>`

`FIGHT <id>` — fight the creature of the hero's current chamber. Chamber must
not be cleared. `hit = atk - danger / 2`, minimum 1. `rounds = ceil(creatureHp
/ hit)` with `creatureHp = danger * 2`. `perRound = max(1, (danger + 1) / 2 -
def / 4)`. Damage taken `= (rounds - 1) * perRound`. On a win the chamber is
cleared, `score += loot * 10 + danger * 3`, one `item` is added to the hero's
inventory and the global loot total grows by `loot`.
Reply win: `FIGHT <id> cleared=<pos> hp=<hp> score=<score> item=<ITEM> rounds=<r>`
Reply loss: `FIGHT <id> dead=1 pos=<pos> rounds=<r>`

`USE <id> <ITEM>` — consume one `HEAL` (+20 hp up to maxhp), `BLADE` (+2 atk),
or `WARD` (+2 def). Missing stock is `ERR NO_ITEM`.
Reply: `USE <id> <ITEM> hp=<hp> atk=<atk> def=<def> left=<n>`

`UNDO [k]` — roll back the last `k` state-changing commands (default 1, 1..64);
history is a stack of full snapshots. Reply: `UNDO <applied> left=<n>`

`RANK <k>` — best `k` heroes (1..8) sorted by score desc, hp desc, id asc.
Each line: `RANK <i> <id> score=<s> hp=<h> alive=<0|1>`

`STATS` — `STATS chambers=<n> cleared=<c> loot=<L> alive=<a> mean=<m> median=<md> top=<id> hp=<sum> density=<p>`
where `mean` is the floor mean of all chamber dangers, `median` the lower
median, `top` the highest-scoring living-or-dead hero id (lower id on ties, 0
when no heroes), `hp` the summed hp of living heroes, and `density` the integer
percentage of cleared chambers.

## Error codes

`ERR SYNTAX` (bad arity/token), `ERR INT` (non-integer), `ERR RANGE`
(out-of-range value), `ERR NOT_INIT`, `ERR STATE`, `ERR NO_HERO`,
`ERR HERO_EXISTS`, `ERR DEAD`, `ERR NO_ITEM`, `ERR ALREADY_CLEARED`,
`ERR NOTHING_TO_UNDO`, `ERR UNKNOWN_CMD`.
