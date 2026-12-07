# Data Trend Analyzer Plus

Integer-only stdin/stdout protocol engine. Every input line is one command; blank lines are ignored.
EOF and `QUIT` terminate with status 0. Invalid input prints one `ERR <CODE>` line and keeps running.

## State

The engine stores named series. Each series has an id, a label, and unique integer points `(x, y)`.
`x` is in `0..10000`, `y` is in `-1000000..1000000`. At most 100 series and 2000 points per series.
Mutation history retains up to 200 complete state snapshots.

## Commands

- `CREATE <id> <label>` creates an empty series. Reply: `CREATED <id>`.
- `ADD <id> <x> <y>` inserts or replaces a point. Reply: `PUT <id> <x> <y>`.
- `DEL <id> <x>` removes a point. Reply: `DELETED <id> <x>`.
- `LIST` lists series in ascending id order. Header `LIST <n>`, then `S <id> <label> <count>`.
- `RANGE <id> <lo> <hi>` lists points with `lo <= x <= hi` in ascending x order.
  Header `RANGE <id> <n>`, then `P <x> <y>`.
- `STATS <id>` reports `STATS <id> <n> <sum> <min> <max> <mean> <median> <mad>`.
  Mean and MAD use truncation toward zero. Median averages the two central values with the same rule.
- `TREND <id>` reports `TREND <id> <n> <slope_milli> <direction>`.
  Slope is exact least-squares covariance divided by variance, scaled by 1000 and truncated toward zero.
  Direction is `UP`, `DOWN`, or `FLAT`. A slope of zero is always `FLAT`.
- `FORECAST <id> <steps>` projects one point per step from the final point using the slope.
  Header `FORECAST <id> <steps>`, then `F <x> <y>` for each future step.
- `RANK <k>` ranks series by slope descending, then id ascending. Header `RANK <n>`, then `R <pos> <id> <slope>`.
- `UNDO` restores the previous successful mutation. Reply: `UNDONE <operation>`.
- `QUIT` exits successfully.

## Errors

`SYNTAX`, `UNKNOWN`, `ID`, `ARGS`, `RANGE`, `EXISTS`, `EMPTY`, `FULL`. All invalid requests are recoverable.
