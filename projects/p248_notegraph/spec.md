# NoteGraph — headless line-protocol graph engine

Input: one command per line on stdin. Blank lines are ignored. `QUIT` or EOF exits 0.
Numeric fields are plain integers (no floats anywhere).

## Commands and exact output

| Command | Output on success |
|---|---|
| `NODE <id> <title> <color> <weight>` | `OK NODE <id>` |
| `EDGE <src> <dst> <label> <weight>` | `OK EDGE <src> <dst>` |
| `DELNODE <id>` | `OK DELNODE <id> <removed_edge_count>` |
| `DELEDGE <src> <dst>` | `OK DELEDGE <src> <dst>` |
| `PATH <src> <dst>` | `PATH <hops> <cost> <id>..<id>` |
| `TOP <k>` | k lines `RANK <i> <id> <indegree> <weight>`, or `EMPTY` when no nodes |
| `STATS` | `STATS nodes=.. edges=.. total_weight=.. mean=.. median=.. components=.. isolated=.. max_indegree=..` |
| `UNDO` | `UNDO <op>` replaying the inverse, e.g. `UNDO NODE <id>` / `UNDO DELNODE <id> <restored_edges>` |

Successor lines: `NODE` also emits `NODE <id> <title> <color> <weight>` on success.
`EDGE` also emits `EDGE <src> <dst> <label> <weight>` on success.

## Validation rules
- id: 1..16 chars from `[A-Za-z0-9_-]`, compared bytewise/lexicographically ascending.
- title: 1..24 chars from `[A-Za-z0-9_-]`.
- label: 1..16 chars from `[A-Za-z0-9_-]`.
- color: one of `red blue green amber violet`.
- node weight: 0..1000; edge weight: 1..1000.
- `PATH` cost = sum of edge weights; ties broken by fewer hops, then lexicographically smallest id sequence.

## Error codes (always stdout, exit 0)
`ERR BAD_ARG`, `ERR DUP_ID`, `ERR NO_NODE`, `ERR DUP_EDGE`, `ERR SELF_EDGE`,
`ERR NO_EDGE`, `ERR BAD_K`, `ERR UNKNOWN_CMD`, `ERR NOTHING_TO_UNDO`.

## Semantics
- Edges are directed; `DELNODE` removes every edge incident to the node (in or out).
- `UNDO` is a stack: each `UNDO` reverts the most recent successful mutation and may be
  repeated back to the initial empty graph; undo of a delete restores the whole edge set.
- `TOP` ranks by indegree desc, then weight desc, then id asc; `k` is clamped to node count.
- `STATS` components are weakly connected components; mean and median are floor integers.
