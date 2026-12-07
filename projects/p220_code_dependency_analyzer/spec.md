# Code Dependency Analyzer (p220)

Headless line-protocol CLI over stdin/stdout. Blank lines are ignored, `EOF` or
`QUIT` terminates with exit code 0. Every rejection prints one `ERR` line and
keeps the process alive.

## State

Each node is `(id, name, kind, loc)`; `id` is a positive integer, `name` is at
most 32 chars of `[A-Za-z0-9_.-]`, `kind` is `module|class|function`, and `loc`
is a non-negative integer. Edges are directed `from -> to`, meaning "from
depends on to". Self edges are rejected; duplicate edges are rejected.

## Commands

- `ADD <id> <name> <kind> <loc>` -> `OK ADDED <id>`
- `DEP <from> <to>` -> `OK DEP <from> <to>`
- `UNDEP <from> <to>` -> `OK UNDEP <from> <to>`
- `DEL <id>` -> `OK DEL <id> <removed_edges>`
- `IMPACT <id>` -> `OK IMPACT <id> <count> [ids...]` (transitive dependents,
  ascending ids; the node itself is excluded)
- `CYCLE` -> `OK CYCLE NONE` or `OK CYCLE <n> <ids...>` where the reported
  cycle is minimal by `(length, lexicographic id sequence)` and starts at its
  smallest id
- `RANK <k> [kind]` -> `OK RANK <k> <count> <id>:<impact> [pairs...]` sorted by
  impact descending then id ascending
- `STATS` -> `OK STATS nodes=<n> edges=<m> orphans=<o> maxdepth=<d>
  avgfan_bp=<b> cyclic=<c>` (`avgfan_bp = edges*10000/nodes`, cyclic counts
  nodes on at least one cycle)
- `UNDO <n>` -> `OK UNDO <applied>` rolling back the last `n` successful
  mutations (bounded by history depth)

## Errors

`ERR PARSE`, `ERR ARGS`, `ERR KIND <kind>`, `ERR NOTFOUND <id>`, `ERR DUP <id>`,
`ERR DUPEDGE <a> <b>`, `ERR SELF <a>`, `ERR NOEDGE <a> <b>`, `ERR FULL`,
`ERR UNKNOWN <cmd>`.
