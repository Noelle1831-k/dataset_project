# p220_code_dependency_analyzer (Model-B)

Static code-dependency graph engine. Pure `stdin -> stdout` line protocol.
All numeric values are exact integers. Unknown command => `ERR UNKNOWN`.
Malformed arity/type => `ERR ARGS`. Missing node => `ERR NOENT`.
Duplicate node => `ERR DUP`. Self edge / duplicate edge => `ERR EDGE`.
Cycle-forming edge => `ERR CYCLE`. Empty graph / empty result => `ERR EMPTY`.
Rollback with no history => `ERR EMPTY`. Every ERR keeps exit code 0.

## Commands

- `REGISTER <module> <loc>` — loc integer 0..1000000, module = [A-Za-z0-9_.:-] max 32.
  Output `OK REGISTERED <module> <loc>`. Duplicate => `ERR DUP`.
- `DEPEND <from> <to>` — directed edge from->to. Both must exist.
  Self edge => `ERR EDGE`; duplicate edge => `ERR EDGE`.
  Rejected when it creates a cycle (reachability check from `to` to `from`).
  Output `OK DEPEND <from> <to> <edgecount>`.
- `UNDEPEND <from> <to>` — remove existing edge, else `ERR NOENT`.
  Output `OK UNDEPEND <from> <to> <edgecount>`.
- `REMOVE <module>` — delete node and all incident edges.
  Output `OK REMOVE <module> <removed_edges> <nodecount>`.
- `ANALYZE` — full graph report; deterministic.
  Output `OK ANALYZE nodes=<n> edges=<e> cycles=<c> roots=<r> leaves=<l> density=<bp>`
  `density` = basis points of edges / (nodes*(nodes-1)) when nodes>1 else 0.
  Then one line per stored edge in (src,dst) lexicographic order:
  `EDGE <src>><dst>`. Cycles are screened at insertion time, so `cycles=0` always.
  Empty graph => `ERR EMPTY`.
- `IMPACT <module>` — reverse reachability set size (direct+transitive dependents),
  excluding the module itself, plus fan-in and fan-out.
  Output `OK IMPACT <module> dependents=<d> direct=<i> fanout=<o>`.
  Unknown => `ERR NOENT`.
- `LEADERBOARD [<k>]` — top-k modules by fan-in desc, loc desc, name asc.
  Default k = 5, k must be 1..10000. Empty graph => `ERR EMPTY`.
  Output `OK LEADERBOARD <k>` then `<rank> <module> in=<i> out=<o> loc=<l>`.
- `ROLLBACK [<steps>]` — replay undo of the last `steps` mutations (default 1).
  steps 1..100000; more than available undoes all available and reports actual.
  Output `OK ROLLBACK <applied> <nodecount> <edgecount>`.
- `INSPECT <module>` — `OK INSPECT <module> loc=<l> out=<o> in=<i> deps=<csv|->`.
- `METRICS` — `OK METRICS nodes=<n> loc_total=<t> mean=<x100> median=<m> p90=<p> outliers=<c>`
  plus `LOC_RANGE min=<a> max=<b> spread=<b-a>`. Mean is floor((total*100)/n);
  median is the upper median; p90 is nearest-rank; outliers exceed 2*floor(mean).
  Empty graph => `ERR EMPTY`.
- `EXIT` / `QUIT` / EOF — exit 0. Blank lines ignored.
