# Dungeon Conqueror — Model-B CLI Spec

Deterministic, tick-based dungeon crawl. Pure stdin -> stdout. Blank lines ignored.
`EXIT` / `QUIT` / EOF end the process with exit code 0. Every invalid line prints a
single `ERR <CODE>` line and keeps the engine alive (exit code stays 0).

## Commands (7)

All arguments are `key=value` tokens. Keys are case-insensitive, values are not
(except class / sort / mode enums, which are case-insensitive).

### INIT depth=<n>
Reset the whole run: heroes, journal and counters. `depth` is the dungeon's
maximum depth, 1..40 (default 10). Reply: `OK INIT depth=<n> seq=<seq>`.

### REGISTER name=<token> class=<WARRIOR|ROGUE|MAGE>
Recruit a hero with a fresh id (1, 2, 3, ...). Name: 1..16 chars, token-safe.
Max 32 heroes. Base HP: WARRIOR 46, ROGUE 38, MAGE 32. Reply:
`OK REGISTER id=<id> name=<name> class=<CLASS> hp=<hp> seq=<seq>`.

### EXPLORE id=<id> rooms=<k>
Descend `k` rooms (1..20), clamped at the dungeon's max depth. Each room costs
`2` HP; the per-room yield is `((depth * 7) + (id * 3) + (k * 5)) % 11 + 1`
and the reported `gold` is that yield multiplied by the rooms actually descended. After
descending, an ambush triggers iff `(depth + id) % 3 == 0`, dealing
`4 + depth // 2` damage and adding `8` score. HP is floored at 1 (never deaths).
Score gains `6` per room. Reply:
`OK EXPLORE id=<id> depth=<d> rooms=<r> gold=<g> hp=<h> ambush=<0|1> seq=<seq>`.

### FIGHT id=<id> power=<p>
Monster power is `12 + depth * 4 + (id % 5) * 2`, hero attack is
`class_base + power + hp // 10` where class_base is WARRIOR 10, ROGUE 8, MAGE 12.
`power` must be 0..99. WIN iff `attack >= monster_power`. Win: gold += `5 + depth * 2`,
score += `20 + depth * 3`, hp -= `monster_power // 6`. Loss: score += `5`,
hp -= `monster_power // 3`. HP floor is 1. Reply:
`OK FIGHT id=<id> result=<WIN|LOSS> attack=<a> monster=<m> gold=<g> hp=<h> seq=<seq>`.

### LOOT id=<id> amount=<a>
Claim a chest. `a` is 0..500; the awarded amount is capped at
`dungeon_max_depth * 10 + 5`.
Gold is added, score += `award // 2`. Reply:
`OK LOOT id=<id> amount=<awarded> gold=<g> seq=<seq>`.

### ROLLBACK to=<seq>
Restore the full run state recorded right after journal sequence `to`
(0 = post-INIT empty state). `to` must be 0..current seq. Journal keeps at most
64 snapshots; the oldest are dropped but seq numbers are never reused. Reply:
`OK ROLLBACK to=<to> seq=<to>`.

### REPORT mode=<state|count|stats|board|filter> [extra keys]
- `state`   → `OK REPORT mode=state heroes=<n> depth_max=<d> seq=<s>` plus one
              `HERO id=<id> name=<n> class=<C> hp=<h> gold=<g> depth=<d> score=<s>` per hero.
- `count`   → `OK REPORT mode=count heroes=<n> alive=<a> total_gold=<g> seq=<s>`.
- `stats`   → aggregate rollup over all heroes:
              `OK REPORT mode=stats n=<n> mean=<m> median=<m> p90=<p> max=<x> outliers=<o>`
              (mean is integer floor, median = lower-middle, p90 = nearest-rank).
- `board`   → `LEADERBOARD k=<k>` optional `k` 1..32 (default 3). Order: score desc,
              gold desc, id asc. Lines: `RANK <i> id=<id> name=<n> score=<s>`.
- `filter`  → optional `class=<C>`, `min_gold=<g>`, `limit=<n>`, `sort=<score|gold|hp|name|id>`
              (default score). Order: primary key per `sort` (name asc, others desc),
              then gold desc, then id asc. Lines:
              `MATCH id=<id> name=<n> class=<C> hp=<h> gold=<g> score=<s>`.

A combat/exploration result leaves the hero below 40% of max HP, an extra
`ALERT id=<id> hp=<h> max=<m>` line follows the `OK` line.

Unknown mode or extra keys → `ERR ARG`. Query report modes never bump the seq.

## Error codes
`ERR SYNTAX` (unknown verb / no `=` token / duplicate key), `ERR ARG` (bad numeric
type, out of range, bad enum, wrong keys), `ERR NOTFOUND` (unknown hero id),
`ERR STATE` (command before INIT), `ERR LIMIT` (registry full).

## Parity notes
All arithmetic is non-negative integer arithmetic. Integer division is floor
division on non-negative values, identical in C / C++ / JS / Python.
