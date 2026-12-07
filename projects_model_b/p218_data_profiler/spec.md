# p218_data_profiler — Model-B specification

## Protocol
The engine reads whitespace-separated command lines from stdin and writes canonical
uppercase result lines to stdout. Blank lines are ignored. `EXIT` and `QUIT` stop
the loop with exit status 0; EOF also stops it. Every malformed request produces
one `ERR <CODE>` line and leaves state unchanged.

## Commands
- `REGISTER id=<id> name=<token> [group=<token>]` creates an empty dataset.
- `UPDATE id=<id> add=<int|NA>` appends a sample.
- `UPDATE id=<id> index=<1-based> value=<int|NA>` replaces one sample.
- `REMOVE id=<id>` drops a dataset.
- `PROFILE id=<id> [band=<non-negative>]` prints profile and outlier count.
- `RANK metric=<mean|median|missing|range|outliers> [top=<n>]` ranks datasets.
- `FILTER [group=<g>] [min_count=<n>] [max_missing_bp=<n>] [min_mean_x100=<n>]` scans.
- `ROLLBACK steps=<n>` restores the state before the last n mutations.

## Exact integer statistics
Values are signed integers in `[-1000000000, 1000000000]`; `NA` is missing.
`missing_bp = missing * 10000 // count`, using non-negative floor division.
`mean_x100` truncates toward zero: `sign(sum) * (abs(sum) * 100 // present)`.
An even-sized median is `(a + b) * 50`; an odd-sized median is `middle * 100`.
`range = max - min`. An outlier differs from the mean by more than `band` whole
units: `abs(value * 100 - mean_x100) > band * 100`. RANK sorts metric descending,
then id ascending; FILTER sorts id ascending.

## Errors
`ERR BAD_ARG`, `ERR UNKNOWN_CMD`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR NO_HISTORY`,
`ERR LIMIT`. All errors exit 0.
