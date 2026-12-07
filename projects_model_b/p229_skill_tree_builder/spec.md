# Skill Tree Builder (Model B)

A stdin/stdout planner for deterministic role-playing skill trees. Every value
is an integer, every tie has a fixed order, and malformed input yields
`ERR <CODE>` (never a crash). `EXIT` or `QUIT` terminates successfully.

## Commands

- `INIT <budget>` — reset the tree and set a point budget (`0..1000000`).
- `NODE <id> <tier> <cost> <maxrank> <prereq>` — add a skill node. `tier` is
  `1..5`, `cost` is `1..999`, `maxrank` is `1..9`; use `NONE` or `-` for no
  prerequisite. A prerequisite must already exist and have a lower tier.
- `LEARN <id> <ranks>` — spend points to add ranks. The prerequisite must be
  completely maxed, ranks may not exceed the node cap, and the point budget
  must cover `ranks * cost`.
- `UNLEARN <id> <ranks>` — refund points. A node with an allocated dependent
  may not lose ranks.
- `ROLLBACK <steps>` — restore the state before the last `steps` successful
  mutations. `steps` must be between 1 and the recorded mutation count.
- `QUERY NODE <id>` — inspect one node.
- `QUERY FILTER tier=<1..5|all> state=<learned|maxed|locked|available|all>`
  — list matching nodes ordered by tier then id.
- `QUERY TOP <k>` — leaderboard of allocated nodes ordered by score descending,
  then ranks, tier, and id.
- `REPORT` — integer summary including budget use, status counts, completion
  basis points, mean tier basis points, median and p90 node cost.
- `EXIT` / `QUIT` — end input processing.

## State and scores

Status is one of `maxed`, `learned`, `locked`, `available`. A locked node has
an unmet prerequisite. Score is
`ranks * tier * 100 + cost * 10 + maxrank`; all arithmetic is exact integer
arithmetic. Completion is `maxed_nodes * 10000 // nodes`.

Errors include `E_SYNTAX`, `E_RANGE`, `E_STATE`, `E_COMMAND`, `E_DUP`,
`E_NOT_FOUND`, `E_PREREQ`, `E_BUDGET`, `E_RANK`, `E_DEPENDENT`, and
`E_ROLLBACK`. Blank input lines are ignored.
