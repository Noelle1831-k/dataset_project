# Board Game Dice Tower Simulator — CLI Spec

Deterministic, integer-only simulation of a dice tower used in board games.
A tower has tiers (deflector levels). Players roll dice that fall through the
tower; each tier applies a deterministic deflection bonus. All arithmetic is
exact integer arithmetic. No RNG is used: "rolls" come from a seeded LCG that
lives inside the engine state (so behavior is fully reproducible).

## Global rules
- Pure stdin -> stdout. Blank lines ignored. `QUIT` or EOF exits 0.
- Every command prints exactly one line, or `ERR <CODE>` on stdout (exit 0).
- Unknown command -> `ERR UNKNOWN_CMD`. Wrong arity -> `ERR ARGS`.
- Non-integer token -> `ERR NUM`. Missing entity -> `ERR NOT_FOUND`.
- Uninitialized game for state commands -> `ERR NO_INIT`.
- All ids are positive integers supplied by the caller.

## State
- `seed` (uint32 LCG state), `tiers` (list of tier values, 0..8 entries),
  `players` (id -> {name, tokens, score, rolls}), `rolls` (list of roll records),
  `history` (undo stack of full snapshots).

## Commands
1. `INIT <seed>` — create/reset game with LCG seed. Prints `OK INIT <seed>`.
   Seed must be 1..2147483647. A second INIT resets everything (allowed).
2. `TIER <value>` — append a tower tier. value 1..9. Max 8 tiers.
   Over capacity -> `ERR CAP`. Prints `OK TIER <value> <count>`.
3. `ADD <player_id> <name>` — add player with 0 tokens/score. Duplicate ->
   `ERR DUP`. Prints `OK ADD <id> <name>`.
4. `ROLL <player_id>` — roll 2 dice through the tower. Base dice are derived
   from the LCG: d1 = 1 + (state % 6), then state advances; d2 likewise.
   Score gained = d1 + d2 + sum(tiers). Record a roll: player, d1, d2,
   gain. Adds gain to player score, increments player rolls, and
   grants tokens equal to the tier count (the tower's coin slot).
   Prints `OK ROLL <id> <d1> <d2> <gain>`.
5. `STEP <player_id> <tokens>` — spend tokens (1..1000) to buy a re-roll
   bonus: gain = tokens // 100 + tier_count. Tokens must be >= cost.
   Cost = tokens. Prints `OK STEP <id> <spent> <gain> <score>`.
   Insufficient tokens -> `ERR FUNDS`. Fewer than 1 tier -> `ERR NOTOWER`.
6. `UNDO` — restore previous snapshot. Empty stack -> `ERR EMPTY`.
   Prints `OK UNDO <remaining_snapshots>`.
7. `QUERY <player_id>` — print `OK QUERY <id> <name> <tokens> <score> <rolls>`.
8. `RANK [<k>]` — top-k players by score desc, then rolls asc, then id asc.
   No argument means all. k must be 1..1000. Prints one line per player:
   `RANK <pos> <id> <name> <score>`; empty result prints `OK RANK 0`.
   A non-empty ranking prints `OK RANK <shown>` as its last line.
9. `STATS` — `OK STATS <players> <rolls> <total_score> <max> <min> <mean> <median>`
   where mean = total_score // players (floor, players>0 else 0), max/min are
   the scores of the best/worst ranked player (0 when empty).
10. `STATE` — `OK STATE <seed> <tiers> <players> <rolls> <snapshots>`
    plus `TIERS <v1> <v2> ...` when tiers exist.
11. `QUIT` — exit 0.

## Tier capacity / ordering
Tiers are appended; sum(tiers) is used for roll gain. Tier values are capped
at 8 entries; ninth TIER yields `ERR CAP`.

## Undo semantics
`ADD`, `ROLL`, `STEP`, and `TIER` push a snapshot BEFORE mutating. `UNDO`
restores the most recent snapshot (player list, tiers, LCG seed, roll log).
`INIT` clears history.

## Determinism notes
LCG: `state = (state * 1103515245 + 12345) % 2147483648` after each draw.
All divisions are floor division on non-negative integers.
