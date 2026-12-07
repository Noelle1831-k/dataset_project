# SecurifyPro Model-B CLI Specification

The engine consumes UTF-8 lines from stdin and writes canonical result lines to stdout. Blank lines are ignored. `EOF`, `EXIT`, and `QUIT` terminate with status 0. Invalid input produces one `ERR <CODE>` line and processing continues.

## Asset model

Assets have `id`, `kind`, `criticality`, `exposure`, and `threat`. IDs are 1-24 characters from `A-Z a-z 0-9 _ -`. Kinds are `HOST`, `SERVER`, `NETWORK`, `IDENTITY`, `DATA`. Ranges are `criticality=1..5`, `exposure=0..10000`, `threat=0..100`; threat defaults to 0.

Risk uses exact integer arithmetic:

`risk = min(10000, criticality * 900 + exposure / 2 + threat * 15)`

`exposure / 2` is non-negative floor division. Status is `SAFE` below 4000, `WATCH` from 4000 through 6999, and `ALERT` at 7000 or above.

## Commands

- `REGISTER id=<id> kind=<kind> criticality=<n> exposure=<n> [threat=<n>]`
  Outputs `REGISTERED id=<id> risk=<n> status=<status> alerts=<active-alert-count>`.
- `UPDATE id=<id> [kind=<kind>] [criticality=<n>] [exposure=<n>] [threat=<n>]`
  At least one mutation field is required. Outputs `UPDATED id=<id> risk=<n> status=<status> alerts=<n>`.
- `REMOVE id=<id>` outputs `REMOVED id=<id> alerts=<n>`.
- `FILTER [kind=<kind>] [status=<SAFE|WATCH|ALERT>] [min_risk=<n>] [max_risk=<n>]`
  Outputs `FILTER count=<n>` followed by zero or more `ASSET id=<id> kind=<kind> risk=<n> status=<status>` lines in ascending ID order. `min_risk` is inclusive and `max_risk` is exclusive.
- `LEADERBOARD [k=<1..10>]` (default 3) outputs `LEADERBOARD k=<n>` then `RANK rank=<n> id=<id> risk=<n> status=<status>` lines. Risk descending, ID ascending on ties. Empty registry is `ERR EMPTY`.
- `REPORT` (no arguments) outputs `SUMMARY total=<n> safe=<n> watch=<n> alert=<n> mean=<n> median=<n> p90=<n> max=<n>`. `REPORT id=<id>` outputs `REPORT id=<id> kind=<kind> criticality=<n> exposure=<n> threat=<n> risk=<n> status=<status>`.
- `ROLLBACK [n=<1..1000000>]` (default 1) reverses the most recent mutations. Each mutation records a pre-image; a register pre-image is absent. It rolls back at most the available history and outputs `ROLLED_BACK n=<actual> remaining=<history-left>`. Empty history is `ERR EMPTY`.
- `EXIT` or `QUIT` stops immediately.

## Errors

`ERR CMD`, `ERR SYNTAX`, `ERR FIELD`, `ERR ARG`, `ERR TYPE`, `ERR RANGE`, `ERR VALUE`, `ERR DUP`, `ERR NOTFOUND`, `ERR EMPTY`. Unknown fields are rejected before required-argument checks. Negative or out-of-range integers use `RANGE`; malformed integers use `TYPE`; bad IDs use `SYNTAX`; bad enum values use `VALUE`.

## Metrics

Mean is integer floor. Median is the upper-middle sorted risk for even counts. P90 uses the nearest-rank index `ceil(0.90 * n) - 1`, computed as `(90*n + 99) / 100 - 1`. All arithmetic remains in non-negative integers.
