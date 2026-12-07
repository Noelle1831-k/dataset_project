# Data Anomaly Detector — Model-B CLI Spec

## Protocol
One command per stdin line. Blank lines are ignored. Commands are case-insensitive.
Every argument is `key=value`. Successful commands print `OK ...`; invalid input prints
`ERR <CODE>` and never changes state. `EXIT` or `QUIT` (or EOF) terminates with code 0.

## Values
- `id`: 1..24 ASCII alphanumerics plus `_` and `-`.
- `name`: 1..32 ASCII alphanumerics plus `_`, `-`, `.`, `/`, `:`.
- `baseline`: integer in `[-1000000, 1000000]`.
- `threshold`: integer in `[1, 1000000]`.
- `value`: integer in `[-1000000, 1000000]`.
- Maximum 100 series and 64 observations per series.
- A series is *flagged* when at least one observation has `abs(value-baseline) > threshold`.

## Commands
### REGISTER id=<id> name=<name> baseline=<int> threshold=<int>
Creates an empty series. Duplicate ids are rejected.

### ADD id=<id> value=<int>
Appends one observation. The 65th observation is rejected with `ERR LIMIT`.

### UPDATE id=<id> [name=<name>] [baseline=<int>] [threshold=<int>]
Changes one or more supplied fields atomically.

### REMOVE id=<id>
Deletes a series. The deletion can be undone by ROLLBACK.

### ROLLBACK
Restores the registry snapshot taken immediately before the latest successful
REGISTER/ADD/UPDATE/REMOVE operation. The journal retains the latest 100 snapshots.

### ANALYZE id=<id>
Prints `OK ANALYZE id=<id> n=<n> mean=<v> median=<v> anomalies=<k> maxdev=<d> score=<bps> rate=<bps>`.
Integer statistics truncate toward zero. `score` is `min(10000, maxdev*10000/threshold)`;
`rate` is `anomalies*10000/n`, or 0 when empty. Anomalies use strict `deviation > threshold`.

### LIST [filter=all|flagged|clean] [sort=id|name|baseline|points|anomalies|score] [order=asc|desc] [limit=<1..100>]
Prints `OK LIST n=<rows>` followed by rows:
`ITEM id=<id> name=<name> baseline=<b> threshold=<t> points=<n> anomalies=<k> score=<bps>`.
Defaults are `filter=all sort=id order=asc limit=100`. Non-id sorts tie-break by id ascending.

## Error codes
`SYNTAX`, `BAD_ARG`, `DUPLICATE`, `NOT_FOUND`, `LIMIT`, `EMPTY`.
