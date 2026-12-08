# Island Resort Simulator - Model B

Deterministic stdin/stdout resort strategy engine. One command per line, blank lines ignored.

## Commands
- `INIT budget=<0..1e9> target=<0..1e9>` resets the resort and journal.
- `BUILD id=<id> kind=<hotel|restaurant|sport|spa> cost=<0..1e9> appeal=<0..1000> capacity=<0..10000>` adds a facility and charges budget.
- `UPDATE id=<id> appeal=<0..1000> capacity=<0..10000>` changes an existing facility.
- `REMOVE id=<id>` removes a facility without refund.
- `TICK guests=<0..1e9> spend=<0..1e9>` runs one deterministic service tick.
- `ROLLBACK n=<0..1e9>` restores a previous state version.
- `REPORT mode=<state|stats|top> [kind=...] [limit=<0..100>] [sort=<appeal|capacity|cost|id>]`
- `EXIT` or `QUIT` ends with exit code 0.

Success lines begin with `OK`, `STATE`, `STATS`, `TOP`, or `FACILITY`. Invalid input emits `ERR <CODE>` and never crashes.
