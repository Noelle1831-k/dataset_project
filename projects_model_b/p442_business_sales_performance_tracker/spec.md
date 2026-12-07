# Sales Performance Tracker (Model B)

Integer-first stdin/stdout line protocol. All amounts are non-negative integer units;
revenue uses integer floor division and basis points (`revenue*10000/goal`).

## Commands
- `REGISTER id rep region amount` -> `OK REGISTER id=.. status=OPEN amount=..`
- `UPDATE id amount` -> `OK UPDATE id=.. amount=..`
- `CLOSE id` -> `OK CLOSE id=.. amount=..`
- `REMOVE id` -> `OK REMOVE id=..`
- `GOAL rep target` -> `OK GOAL rep=.. target=..`
- `REPORT rep` -> one report line, `ERR EMPTY` when unknown
- `FILTER [region=R] [status=OPEN|CLOSED|ANY] [min=N] [max=N]` -> sorted REC lines or NONE
- `LEADERBOARD k` -> ranked closed-revenue lines or NONE
- `ROLLBACK n` -> `OK ROLLBACK n=.. remaining=..`
- `EXIT` / `QUIT` / EOF terminate with status 0.

## Rules
Identifiers are ASCII alphanumerics plus `_`/`-`, normalized to upper case.
Duplicate ids are rejected. Removing a missing id is an error. Closed records may be
updated but only OPEN records may be closed. Goals require a positive target and do not
require an existing rep. History stores one pre-mutation snapshot per successful mutation.

Errors are `ERR SYNTAX`, `ERR ARG`, `ERR CMD`, `ERR EXISTS`, `ERR NOT_FOUND`,
`ERR STATE`, `ERR RANGE`, or `ERR EMPTY`; every error still exits 0 at EOF.
