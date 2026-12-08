# Party Class Balancer — Model B

Pure stdin/stdout line protocol. Blank lines are ignored; `EXIT`, `QUIT`, or EOF terminate with status 0.
Every malformed or rejected command emits one `ERR <CODE>` line and processing continues.

## Entities

A class has a unique `id` (1..12 ASCII alphanumerics, `_` or `-`), a role
(`TANK`, `HEAL`, `DPS`, `SUPPORT`), and integer `power` (0..100), `synergy`
(0..100), `cost` (1..999).  The class score is `2*power + synergy`.

## Commands

- `REGISTER <id> <role> <power> <synergy> <cost>` → `OK REGISTER <id>`
- `UPDATE <id> <field> <value>` → `OK UPDATE <id> <field> <value>`
  (`field` is `role`, `power`, `synergy`, or `cost`)
- `REMOVE <id>` → `OK REMOVE <id>`
- `ROLLBACK <n>` → `OK ROLLBACK <applied>`; last `n` successful mutations are undone
- `FILTER <role|ALL> <min_power> <max_cost>` → `FILTER <count>` then
  `R <id> <role> <power> <synergy> <cost>`, sorted by id
- `LEADERBOARD <k>` → `LEADERBOARD <count>` then `L <rank> <id> <score>`,
  score descending then id ascending
- `RECOMMEND <budget>` → `RECOMMEND <members> <score> <cost>` then
  `P <role> <id>`, one per selected role in TANK, HEAL, DPS, SUPPORT order
- `REPORT` → one key/value summary line with counts, basis-point averages,
  and the current best class
- `EXIT` / `QUIT` → exit 0

## Recommendation rule

At most the best four registered candidates per role are considered (score
descending, then cost ascending, then id ascending).  All subsets containing
at most one class per role are enumerated exactly.  A subset's value is the
sum of member scores plus 50 per member, plus a 300 four-role balance bonus.
The winner maximizes value, then minimizes total cost, then has the lexicographically
smallest ordered id list.  It must respect the non-negative integer budget.

## Error codes

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR DUP_ID`, `ERR NOT_FOUND`,
`ERR EMPTY_JOURNAL`, `ERR NO_PARTY`.
