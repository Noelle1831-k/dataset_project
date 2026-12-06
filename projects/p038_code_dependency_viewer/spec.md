# p038_code_dependency_viewer — Spec

Line protocol on stdin -> stdout. Blank lines are ignored. Every error prints a
single line `ERR <CODE>` and the process still exits `0`. `QUIT` or EOF exits `0`.

## Model

A directed dependency graph. Nodes are code modules, each carrying an
`id`, a `name`, a `kind` (`MOD` or `CLASS`) and an integer `lines` count.
Edges are directed pairs `from > to` meaning "from depends on to". Edge
pairs are unique; self loops are rejected.

Identifiers: 1..32 chars from `[A-Za-z0-9_-]`.

## Commands

### ADD `<id>` `<name>` `<kind>` `<lines>`
Creates a module. `kind` in {MOD, CLASS}, `lines` in 0..1000000.
Check order: arity, id/name validity, kind, lines, then duplicate id.
- ok: `OK ADD <id>`
- err: `ERR BAD_ARGS` | `ERR BAD_KIND` | `ERR BAD_LINES` | `ERR DUP_ID`

### DEP `<from>` `<to>`
Adds the directed edge `from > to`.
Check order: arity, identifier validity, from exists, to exists, self edge,
duplicate edge.
- ok: `OK DEP <from> > <to>`
- err: `ERR BAD_ARGS` | `ERR NO_SUCH <id>` | `ERR SELF_DEP` | `ERR DUP_EDGE`

### DEL `<id>`
Removes the module and every edge incident to it (either direction).
- ok: `OK DEL <id> <removed_edges>`
- err: `ERR BAD_ARGS` | `ERR NO_SUCH <id>`

### PATH `<from>` `<to>`
Breadth-first shortest directed dependency path. Neighbours are expanded in
ascending id order, so the answer is unique.
- ok: `PATH <hops> <n0> > <n1> > ...` (a node is equal to itself, hops 0)
- unreachable: `PATH -1`
- err: `ERR BAD_ARGS` | `ERR NO_SUCH <id>`

### IMPACT `<id>`
Transitive reverse closure: every module that reaches `<id>` through one or
more directed edges (i.e. would be impacted by a change to `<id>`).
- ok: `IMPACT <count> <sorted ids...>` (ids ascending, trailing space trimmed;
  when count is 0 the payload is exactly `IMPACT 0`)
- err: `ERR BAD_ARGS` | `ERR NO_SUCH <id>`

### TOP `<k>`
Ranks all modules by impact size descending, then `lines` descending, then
`id` ascending. Prints the first `k` rows (k clamped to module count).
- ok: two or more lines
```
TOP <n>
<rank> <id> <impact> <lines>
```
- err: `ERR BAD_ARGS` (k must be a non-negative integer in 0..1000000)

### LIST `<kind>`
Lists modules whose kind matches; `<kind>` may also be `ALL`.
- ok:
```
LIST <n>
<id> <name> <kind> <lines> <indeg> <outdeg>
```
(rows sorted by id ascending)
- err: `ERR BAD_ARGS` | `ERR BAD_KIND`

### STATS
Global aggregate, one line, exact integer arithmetic (mean is floor division).
- ok: `STATS modules=<m> edges=<e> mod=<a> class=<b> lines=<t> mean=<t/m> max=<mx> isolated=<iso>`
`isolated` counts modules with indegree 0 and outdegree 0.

### UNDO
Restores the graph snapshot taken before the most recent successful ADD, DEP
or DEL. At most 64 snapshots are retained (oldest are dropped).
- ok: `OK UNDO`
- err: `ERR NO_UNDO`

### QUIT / EOF
Exit 0.
