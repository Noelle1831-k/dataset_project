# Party Class Analyzer — Model-B CLI Contract

Pure line protocol on stdin -> stdout. Blank lines are ignored. Token separators are
one or more spaces. Every token after the command is `key=value`. Unknown keys,
duplicate keys, missing required keys and non-integer numbers are `ERR BAD_ARG`
(or `ERR SYNTAX` when the line is structurally broken). All failures print one
`ERR <CODE>` line and keep the process alive with exit code 0.

## Vocabulary

CLASS -> ROLE: WARRIOR=tank, PALADIN=tank, PRIEST=heal, MAGE=dps, ROGUE=dps,
RANGER=dps. Stats `atk`, `def`, `sup` are integers in `0..100`. Member ids are
`[A-Za-z0-9_]{1,16}` and unique. The roster holds at most 32 members.

## Commands

| Command | Syntax | Success output |
|---|---|---|
| REGISTER | `REGISTER id=<> class=<> atk=<0..100> def=<> sup=<>` | `OK REGISTER id=<id> total=<n>` |
| UPDATE | `UPDATE id=<> field=<class\|atk\|def\|sup> value=<>` | `OK UPDATE id=<id> field=<f> value=<v>` |
| REMOVE | `REMOVE id=<>` | `OK REMOVE id=<id> total=<n>` |
| ROLLBACK | `ROLLBACK [steps=<1..64>]` | `ROLLBACK undone=<k> depth=<n> last=<cmd>` |
| PARTY | `PARTY size=<1..4> [min_atk=<0..100>] [min_sup=<0..100>]` | `OK PARTY size=<> score=<> ids=<a,b,c>` |
| FILTER | `FILTER [class=<>] [role=<>] [min_atk=<>] [max_atk=<>]` | `FILTER count=<n>` + member lines |
| REPORT | `REPORT` | one `REPORT ...` aggregate line |
| EXIT / QUIT | `EXIT` | `BYE` then exit 0 |

Member line: `MEMBER id=<id> class=<C> role=<r> atk=<a> def=<d> sup=<s> total=<t>`.
FILTER results are ordered by id ascending. FILTER with no predicates is valid.

## Party score (exact integer arithmetic)

For a chosen subset of `n` members with column sums `off`, `def`, `sup`:

```
total   = off + def + sup
maxv    = max(off, def, sup)
minv    = min(off, def, sup)
balance = (minv * 1000) // maxv            # 0 when maxv == 0
synergy = distinct_class_count * 12
coverage= 40 if tank, dps and heal are all present else 0
score   = (total // n) + (balance // 10) + synergy + coverage
```

`PARTY` enumerates every eligible subset of the requested size (members sorted by
id, ascending combinations) and keeps the highest score; ties keep the first
enumerated subset, i.e. the lexicographically smallest id tuple. `min_atk` /
`min_sup` remove members before enumeration.

## Rollback semantics

Each successful REGISTER / UPDATE / REMOVE appends one undo record (bounded to the
most recent 64). `ROLLBACK` replays inverse operations newest-first; `depth` is the
remaining record count. Rolling back an empty journal is `ERR JOURNAL_EMPTY`.

## Report

`REPORT count=<n> atk_mean=<> def_mean=<> sup_mean=<> atk_median=<> sd_total=<> balance=<bp> top=<id>`
means use non-negative floor division; `atk_median` is the lower median
`sorted[(n-1)//2]`; `sd_total` is `isqrt(sum((t-mean_t)^2)//n)` with
`mean_t = sum_total//n`; `balance` is the roster's min/max column-sum basis points;
`top` is the highest member `total` (ties -> smallest id), `-` on an empty roster.

## Error codes

`SYNTAX`, `UNKNOWN_COMMAND`, `BAD_ARG`, `BAD_VALUE`, `DUPLICATE`, `NOT_FOUND`,
`EMPTY`, `PARTY_SIZE`, `TOO_MANY`, `JOURNAL_EMPTY`.
