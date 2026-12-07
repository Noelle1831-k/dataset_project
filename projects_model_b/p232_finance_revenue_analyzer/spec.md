# Finance Revenue Analyzer

Integer-only revenue ledger. Input is whitespace-separated command lines; blank lines are ignored.
Revenue and targets are integer cents. Successful mutating commands snapshot state before mutation.

## Commands
- `REGISTER id=<word> name=<word> category=<product|service|subscription|other> target=<0..1000000000>`
- `BOOK id=<word> amount=<1..1000000000>` adds revenue; prints current revenue.
- `ADJUST id=<word> delta=<-1000000000..1000000000>` changes revenue; total must stay >= 0.
- `REMOVE id=<word>` deletes a source.
- `FILTER [category=<category>] [min=<0..MAX>] [max=<0..MAX>]` emits matching records, revenue desc then id asc.
- `REPORT` emits totals, attainment basis points, floor mean/median, p90, outlier and target counters.
- `ROLLBACK` restores the most recent pre-mutation state.
- `EXIT` or `QUIT` exits 0; EOF also exits 0.

## Outputs
Mutators print `OK <op> <id>` (BOOK/ADJUST include resulting revenue).
FILTER prints `SRC id category revenue target bps` lines then `COUNT=<n>`.
REPORT prints `SOURCES=`, `TOTAL=`, `TARGET=`, `ATTAIN_BPS=`, `MEAN=`, `MEDIAN=`, `P90=`, `OUTLIERS=`, `ON_TARGET=`, `BELOW_TARGET=`, `TOP=`.
Errors print one `ERR <CODE>` line and keep exit code 0: SYNTAX, ARG, RANGE, DUPLICATE, NOT_FOUND, STATE, EMPTY.
All divisions are non-negative floor division. Ties always resolve by id ascending.
