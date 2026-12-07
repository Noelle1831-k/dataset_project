# Medieval Kingdom Builder — Model-B Specification

Deterministic, integer-only stdin -> stdout simulation of a medieval realm. No wall clock,
no RNG, no floating point. Every command emits one or more single-line records and every
invalid input yields a single `ERR <CODE>` line while the process keeps running (exit 0).

## Protocol

* One command per line. Leading/trailing whitespace is trimmed; blank lines are ignored.
* The first token is the command verb (case-sensitive upper case). Remaining tokens are
  `key=value` pairs. Duplicate keys or malformed tokens are a syntax error.
* Numeric values are strict decimal integers (optional leading `-`, 1..9 digits).
* `EXIT`, `QUIT` or EOF terminate the loop with exit status 0.

## Commands

| Command | Arguments | Meaning |
| --- | --- | --- |
| `INIT` | `gold= food= wood= stone= [pop=10] [army=0]` | Establish the kingdom; only once. |
| `BUILD` | `type=castle\|farm\|market\|barracks\|wall` | Spend resources, append a level-1 structure. |
| `UPGRADE` | `id=<n>` | Raise a structure level by one, max level 5. |
| `TICK` | `turns=<1..50>` | Advance the simulation loop, producing and consuming. |
| `DIPLOMACY` | `faction=<letters> stance=war\|neutral\|ally` | Record a treaty stance. |
| `MARCH` | `faction=<letters> troops=<1..9999>` | Spend army on a deterministic campaign. |
| `REPORT` | `[type=] [minlevel=] [sort=score\|level\|id] [top=<n>]` | Filter/sort structures and print metrics. |
| `ROLLBACK` | `steps=<1..64>` | Restore the journal snapshot taken before the last N mutations. |

`EXIT`/`QUIT` end the session. Unknown verbs produce `ERR UNKNOWN_CMD`.

## Economy (per tick, integer arithmetic)

Base income: gold +5, food +4, wood +2, stone +1. Structure production per level:
castle stone +1 and defense 40; farm food +6 wood +2; market gold +8; barracks army +4
and defense 15; wall defense 25. Every allied treaty adds gold +2.

Food consumption is `pop // 3`. A negative food balance sets food to 0, reduces pop by 2
(floor 1) and increments the famine counter; a balance of at least 20 grows pop by 1
(cap 999). Resource pools clamp to `0..999999`; army clamps to `0..9999`.

## Warfare

`foe = 40 + (sum((i+1) * ord(ch) for faction)) % 60`, adjusted `-15` for a `war` stance
and `+10` for `neutral`; allied factions cannot be attacked (`ERR ALLIED`).
`power = troops * 2 + defense`. Victory when `power >= foe`, granting loot
`10 + troops // 5` gold, one win and consuming the committed troops. Defeat costs
`troops // 2` army and 25 gold.

## Journal

Every successful BUILD / UPGRADE / TICK / DIPLOMACY / MARCH records a full snapshot
(structure list, treaties, counters) before mutating. Up to 64 snapshots are retained,
oldest discarded. `ROLLBACK` restores the snapshot `steps` positions back.

## Output records

Mutating commands answer `VERB ok=1 ...` followed by the canonical state suffix
`turn= gold= food= wood= stone= pop= army= defense= structures= score=`.
`REPORT` answers `REPORT ok=1 matched= shown= total_score= mean_level_x10= median_score= max_score=`
then one `ROW id= type= level= score=` per selected structure.

Errors: `ERR NO_KINGDOM`, `ERR ALREADY_INIT`, `ERR SYNTAX`, `ERR BAD_ARG`, `ERR BAD_TYPE`,
`ERR BAD_STANCE`, `ERR BAD_VALUE`, `ERR NO_RESOURCES`, `ERR NOT_FOUND`, `ERR MAX_LEVEL`,
`ERR DUPLICATE`, `ERR MAX_STRUCTURES`, `ERR NO_HISTORY`, `ERR NO_ARMY`, `ERR ALLIED`,
`ERR UNKNOWN_CMD`.

## Modules

lexer (tokenizer/validators), domain (entities & tables), registry (indexed repository),
ops (stateful rules), journal (snapshots/rollback), search (filter/sort/top-k),
metrics (rollups & formatting), main (router & loop). Ten source files per language,
flat under `<lang>/src/`.
