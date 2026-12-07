# TeamRecruiter CLI Specification

`TeamRecruiter` is a deterministic stdin/stdout talent-scouting simulation. Every
token is whitespace-separated, commands are case-insensitive, and blank lines are
ignored. A successful command prints a line beginning with `OK`, except query,
ranking, and statistics commands which print their documented result blocks. Any
invalid command prints exactly one `ERR <CODE>` line and leaves state unchanged.

## State

The engine owns a scouting pool of players. A player has a unique `id`, `name`,
`role`, `skill` (0..100), `potential` (0..100), and integer `cost`. A player is
either unsigned (available) or signed to the roster. The state also has an integer
`budget`, a roster `cap`, and a LIFO action history used by `UNDO`.

Composite recruiting value is `skill * 3 + potential * 2 - cost`.

## Commands

- `INIT budget cap` resets all state and history. `budget >= 0`, `1 <= cap <= 1000`.
  Prints `OK`.
- `ADD id name role skill potential cost` adds an unsigned player. `id`, `name`,
  and `role` are non-empty tokens of at most 63 characters, id must be unique,
  `0 <= skill <= potential <= 100`, and `cost >= 0`. Prints `OK id`.
- `SIGN id` moves an unsigned player to the roster, requires roster room and
  sufficient budget, then deducts cost. Prints `OK budget roster_size`.
- `RELEASE id` removes a signed player and refunds `floor(cost / 2)`.
  Prints `OK refund budget`.
- `TRAIN id delta` raises a signed player's skill by `1..10` without exceeding
  potential, charging `delta * 3`. Prints `OK new_skill budget`.
- `UNDO` reverses the most recent successful ADD, SIGN, RELEASE, or TRAIN.
  Prints `OK ACTION`, or `ERR NO_HISTORY` when no action remains.
- `QUERY role min_skill max_cost` lists unsigned players matching the role
  (`*` means any role), skill at least `min_skill`, and cost at most `max_cost`.
  Prints `COUNT n` followed by one `PLAYER id skill potential cost` per player,
  sorted by ascending id.
- `RANK k` ranks unsigned players by descending value, then descending skill,
  descending potential, and ascending id. Prints `RANK n` followed by
  `RANK position id score` lines, capped at `k`.
- `STATS` prints one line:
  `STATS unsigned signed budget avg_skill avg_potential signed_cost top_role`.
  Averages are floor integer averages over all players. `top_role` is the unsigned
  role with the greatest total value (lexicographic tie-break), or `-` if none.
- `QUIT` or `EOF` exits with status 0.

## Error Codes

`NO_INIT`, `BAD_ARGS`, `BAD_NUM`, `BAD_RANGE`, `DUP_ID`, `NOT_FOUND`,
`ALREADY_SIGNED`, `NOT_SIGNED`, `CAP_FULL`, `NO_BUDGET`, `POOL_FULL`,
`NO_HISTORY`, `STATE_ERROR`, `UNKNOWN_CMD`.

The process never crashes on malformed input; unknown syntax produces
`ERR BAD_ARGS` and exits normally at EOF.
