# Code Dependency Viewer (Model B)

A deterministic stdin-to-stdout graph console. One command per line; blank
lines are ignored; `EXIT` or `QUIT` terminates with code 0. IDs are 1..24
characters from `[A-Za-z0-9_.:-]` and are case sensitive. Kinds are `module`
or `class`. Complexity is an integer in `0..1000`.

## Commands

- `REGISTER <id> <kind> <complexity> [deps=<id,id,...>]` creates a node.
  Dependencies must already exist; `deps=-` means no edges.
- `UPDATE <id> [kind=<kind>] [complexity=<n>] [deps=<list>]` updates at least
  one field. Replacement dependency lists must refer to existing nodes.
- `REMOVE <id>` deletes a node only when no registered node depends on it.
- `IMPACT <id> [depth=<0..10>]` reports reverse transitive dependents by
  breadth-first distance (default depth 3), sorted by distance then ID.
- `FILTER [kind=<kind>] [min=<n>] [max=<n>] [sort=id|complexity|deps|fanout] [limit=<n>]`
  prints a summary and selected nodes. Ranges are inclusive; limit defaults
  to unlimited. Summary uses the full pre-limit match set.
- `ROLLBACK <n>` restores the registry from `n` successful mutations before
  the current state and truncates that transaction suffix.

All replies begin with `OK <COMMAND>` followed by stable `key=value` fields.
Recoverable failures print one `ERR <CODE> [detail]` line and the process
continues. Exit status is always 0. Arithmetic uses only integer hundredths:
mean and median are rendered with exactly two fractional digits.

## Sorting

`complexity` and `deps` sort descending; `fanout` (direct reverse dependents)
sorts descending; every tie falls back to ascending ID. `id` sorts ascending.

## Error codes

`ARGS`, `ID`, `KIND`, `RANGE`, `OPT`, `DUP_OPT`, `DUPLICATE`,
`NOT_FOUND`, `DEP_NOT_FOUND`, `SELF_DEP`, `DUP_DEP`, `IN_USE`,
`NOT_ENOUGH`, `UNKNOWN_CMD`.
