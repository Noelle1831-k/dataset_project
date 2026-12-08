# War Strategy+ (Model-B)

Deterministic stdin -> stdout strategy engine. One command per line, blank
lines ignored, `EXIT`/`QUIT` or EOF terminates with exit code 0.

## Commands
- `INIT` clears territories, turn counter, and rollback journal.
- `REGISTER id=<id> owner=<owner> terrain=<plains|hills|forest|coast>` plus
  optional `income`, `troops`, `defense`, `fort`, `develop`, `gold`.
- `MOBILIZE id=<id> mode=<train|fortify|develop>`; `train` needs `troops=N`.
- `MARCH from=<id> to=<id> troops=N` resolves one deterministic battle, advances
  the turn, then credits each territory's income to its gold.
- `ROLLBACK [n=1]` restores the state captured before the n-th most recent
  mutation (REGISTER/MOBILIZE/MARCH).
- `REPORT mode=<filter|leaderboard|stats> ...` emits filtered/sorted territories,
  owner scores, or integer statistical rollups.
- `INSPECT id=<id>` emits one canonical territory record.

## Invariants and arithmetic
All values are non-negative integers. Combat powers use basis points (10000 =
100%), and every division is floor division on non-negative values. Ties are
broken deterministically by id or owner string ascending. Invalid input prints
`ERR <CODE>` and the process continues with exit code 0.
