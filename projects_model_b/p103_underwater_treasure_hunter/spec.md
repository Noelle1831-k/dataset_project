# Underwater Treasure Hunter - Model B Spec

Deterministic, integer-only expedition simulator. Input and output are line oriented.

## State
An engine starts uninitialised. `INIT` archives previous runs and resets the active expedition.
Site profiles: `reef` depth 10 / oxygen 8, `cave` depth 30 / oxygen 15, `wreck` depth 50 / oxygen 22.

## Protocol
- `INIT [capacity=60] [oxygen=100]` resets active state; capacity is 1..500, oxygen 1..200.
- `DIVE site=<reef|cave|wreck>` consumes oxygen, increments turn and dive count, emits one deterministic find.
- `COLLECT id=<n>` loads an uncollected find if cargo weight fits capacity.
- `SURFACE` banks the cargo score: cargo_value + cargo_weight*3 + dives*5; creates a run record.
- `ROLLBACK [steps=1]` restores snapshots for the preceding 1..N mutating actions.
- `REPORT [min_value=0] [top=3]` emits STATE, filtered ARTIFACT rows, top RANK rows and END.
- `EXIT` or `QUIT` or EOF exits 0. Blank lines are ignored.

All failures print `ERR CODE ...` and leave the process healthy. Unknown commands print `ERR CMD ...`.
Artifact generation uses turn, dive count and site index only. Integers are signed 64-bit safe.
