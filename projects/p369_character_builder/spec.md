# p369_character_builder — Spec

Deterministic stdin->stdout line protocol engine for building RPG characters.

## State
- Budget: `points` (int, default 10) — unspent attribute points pool.
- Characters keyed by unique string id `cid`, stored in insertion order.
- Character fields: `cid`, `name`, `race`, `klass`, `level` (>=1), `str`, `dex`, `int`, `vit`, `score`, `equipped` (list of item ids), `alive` (bool).

Derived formulas (exact integer only, no floats):
- `mod(v) = (v - 10) // 2` applied only to v>=0 -> use floor for non-negative, so v<10 yields negative; to stay sign-safe: `mod(v) = (v - 10) if v >= 10 else -((10 - v + 1) // 2)`. Simpler: `mod(v) = (v - 10 + 1000) // 2 - 500` (exact symmetric integer floor for any int).
- `score = level * 100 + mod(str) * 7 + mod(dex) * 5 + mod(int) * 6 + mod(vit) * 8 + (equipped_count * 15)`
- `power = (str + dex + int + vit) * 2 + level * 3 + equipped_count * 11`
- `rank_key` = (-score, -level, cid asc)

## Commands (EOF or QUIT -> exit 0; blank lines ignored)
1. `INIT <points>` — set pool budget (1..100000). `ERR INIT` on bad args. Resets all characters and history. Prints `OK INIT <points>`.
2. `CREATE <cid> <name> <race> <klass>` — race in {human,elf,dwarf,orc}, klass in {warrior,mage,rogue,cleric}. cid/name non-empty alnum/_ (<=16 chars). Duplicate -> `ERR DUPLICATE`. Prints `OK CREATE <cid>`.
3. `SET <cid> <attr> <value>` — attr in {str,dex,int,vit,level}; value 1..999. level change allowed. Prints `OK SET <cid> <attr> <value>`. Missing -> `ERR NOTFOUND`.
4. `EQUIP <cid> <item>` — item alnum/_ <=12; max 4 items, no duplicates. `ERR FULL` if 4, `ERR DUPLICATE` if repeat. Prints `OK EQUIP <cid> <item>`.
5. `LEVELUP <cid> <n>` — n in 1..20. Each level costs 3 points; insufficient -> `ERR POINTS` (no partial change). level += n, points -= 3*n. Prints `OK LEVELUP <cid> <level> <points>`.
6. `DEL <cid>` — removes character, pushes to history. `ERR NOTFOUND` if absent. Prints `OK DEL <cid>`.
7. `GET <cid>` — prints `CHAR <cid> <name> <race> <klass> <level> <str> <dex> <int> <vit> <score> <power> <eqcount> <points>`.
8. `LIST [race] [klass]` — optional filters; prints `LIST <count>` then one `ROW` line per char in insertion order: `ROW <cid> <score> <power> <level>`.
9. `TOP <k>` — k 1..100; prints `TOP <n>` then rows sorted by rank_key, `TRANK <i> <cid> <score>`.
10. `UNDO` — reverts last mutating op (CREATE/SET/EQUIP/LEVELUP/DEL). Empty -> `ERR EMPTY`. Prints `OK UNDO <op>`.
11. `STATS` — prints `STATS <count> <total_score> <mean_score> <max_score> <min_score> <total_power> <spent_points>`; mean uses integer floor division by count; count==0 -> all zeros.
12. `QUIT` — exit 0.

All invalid input -> `ERR <CODE>` on stdout, continue, exit code 0.

## Error codes
`ERR INIT`, `ERR ARGS`, `ERR RACE`, `ERR CLASS`, `ERR VALUE`, `ERR DUPLICATE`, `ERR NOTFOUND`, `ERR FULL`, `ERR POINTS`, `ERR EMPTY`, `ERR RANGE`, `ERR UNKNOWN`.
