# Board Game Art Designer CLI Specification

A deterministic studio for managing visual assets (boards, cards, tokens).
All input is a line protocol on stdin. Blank lines are ignored. `QUIT` or EOF
terminates with exit status 0.

## Asset record

`id kind name palette complexity layer`

- `id`: integer 1..1000000, unique among active assets.
- `kind`: `board`, `card`, or `token`.
- `name`: 1..32 characters from letters, digits, `_`, and `-`.
- `palette`: integer 1..8.
- `complexity`: integer 0..100.
- `layer`: integer 0..5.
- Visual score: `complexity * 100 + palette * 10 + layer * 5`.

The studio holds at most 128 active assets and 1024 undo snapshots.

## Commands

- `ADD id kind name palette complexity layer` creates an asset.
- `UPDATE id palette complexity layer` changes visual parameters.
- `DELETE id` removes an active asset.
- `UNDO count` restores up to `count` pre-mutation snapshots.
- `QUERY kind minComplexity maxLayer` selects assets; `ALL` matches every kind.
  Results are ordered by score descending, then id ascending.
- `RANK kind topK` returns the best assets; ties break by ascending id.
- `STATS` reports count, complexity sum, mean in basis points, integer median,
  score sum, best id, distinct palette count, and mean layer in basis points.

Successful writes print `OK ...`. Queries and ranks print `OK n` followed by
`ASSET id kind name palette complexity layer score` or
`RANK position id score` lines. Statistics print one `STATS ...` line.

## Errors

Invalid input prints exactly one `ERR CODE` line and never changes state:
`ERR CMD`, `ERR SYNTAX`, `ERR ID`, `ERR KIND`, `ERR ARG`, `ERR DUP`,
`ERR FULL`, `ERR NOT_FOUND`, `ERR NO_HISTORY`.
