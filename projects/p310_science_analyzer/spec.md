# Science Analyzer CLI Specification

The engine reads one command per line from standard input. Blank lines are
ignored. `QUIT` or end of input terminates with exit code 0. Every entity is an
integer measurement identified by a case-sensitive id, grouped under a
case-insensitive metric name. Values are signed integers in `[-1000000,1000000]`.

## Commands

- `ADD <id> <metric> <value>` inserts a measurement; duplicate ids are rejected.
- `UPDATE <id> <value>` changes an existing measurement.
- `DEL <id>` removes an existing measurement.
- `UNDO` reverses the most recent successful mutation.
- `LIST <metric>` lists measurements by descending value and ascending id.
- `STATS <metric>` reports count, sum, min, max, truncated integer mean and median.
- `RANK <metric> <k>` reports the first `k` measurements in list order.
- `OUTLIERS <metric> <factor>` reports values farther than `factor * MAD` from
  the metric median, where MAD is the median absolute deviation.
- `REPORT` summarizes every metric in ascending metric-name order.

Successful mutations print `OK ...`; listings print one header line followed by
zero or more detail lines. Empty statistics are represented by zeros. Invalid
commands never crash: they print an `ERR <CODE>` line and processing continues.

Error codes are `SYNTAX`, `COMMAND`, `ID`, `METRIC`, `VALUE`, `ARG`, `DUP`,
`MISSING`, and `EMPTY`. Arithmetic is exact integer arithmetic with division
truncated toward zero, so all four language implementations agree byte-for-byte.
