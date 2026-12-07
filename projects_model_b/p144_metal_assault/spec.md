# Metal Assault — Model B CLI Spec

Pure stdin/stdout line protocol. Blank lines are ignored. EOF or `EXIT` exits 0.
All arithmetic is integer. Errors print one `ERR <CODE>` line and never change state.

## Commands
- `INIT [capacity=N | N]` — reset all state; capacity 1..512, default 64.
  Output: `OK INIT capacity=<n> count=0`
- `REGISTER <id> <ROLE> <hp> <atk>` — add unit. id 1..16 chars `[A-Za-z0-9_-]`,
  ROLE in ASSAULT/RECON/SUPPORT, hp 1..1000, atk 1..500.
  Output: `OK REGISTER id=<id> role=<role> hp=<hp> atk=<atk>`
- `ENGAGE <attacker> <target> <power>` — damage = attacker atk + power (power 0..500).
  Output: `HIT attacker=<id> target=<id> damage=<d> hp=<remaining> status=<ACTIVE|KIA>`
- `REMOVE <id>` — delete a unit. Output: `OK REMOVE id=<id>`
- `ROLLBACK <n>` — undo up to n successful mutations (n 1..128).
  Output: `OK ROLLBACK undone=<actual> journal=<remaining> count=<count>`
- `REPORT [role=ROLE] [top=N]` — aggregate surviving units and score leaderboard.
  `SUMMARY count=<n> active=<a> kia=<k> hp_total=<h> atk_mean=<m> hp_median=<md>`
  then up to top (0..10, default 3) lines:
  `RANK rank=<i> id=<id> score=<s> hp=<hp> atk=<atk> role=<role>`
  score = 2*hp + 3*atk + role bonus (ASSAULT 25, RECON 20, SUPPORT 30) + 10*kills.
- `EXIT` — stop with exit code 0.

Errors: `ERR SYNTAX`, `ERR BAD_INT`, `ERR RANGE`, `ERR BAD_ID`, `ERR BAD_ROLE`,
`ERR DUP_ID`, `ERR FULL`, `ERR NOT_FOUND`, `ERR SAME_ID`, `ERR KIA`,
`ERR TARGET_DOWN`, `ERR UNKNOWN_CMD`, `ERR BAD_FIELD`, `ERR BAD_VALUE`.
