# Medical Health Tracker — CLI Contract

All input is read from stdin, one command per line. Blank lines are ignored.
`EOF`, `EXIT`, and `QUIT` end the process with exit code 0. Bad commands never
change state and always print one `ERR <CODE>` line while the process continues.

## Commands

- `REGISTER id=<id> name=<name> age=<0..120> sex=<M|F|X>`
  Creates a user. IDs and names accept 1–16/1–24 alphanumeric, `_`, or `-`
  characters. Returns `OK REGISTER id=<id>`.
- `LOG id=<id> metric=<steps|sleep|nutrition|stress|exercise> value=<int>`
  Appends a measurement. Ranges: steps 0..50000, sleep 0..1440, nutrition
  0..10000, stress 0..100, exercise 0..1440. Returns
  `OK LOG id=<id> metric=<metric> value=<value>`.
- `UPDATE id=<id> metric=<metric> value=<int>`
  Replaces the user's latest measurement for that metric; `ERR NO_RECORD` if
  absent. Returns `OK UPDATE id=<id> metric=<metric> value=<value>`.
- `REMOVE id=<id>` deletes a user and all records; returns `OK REMOVE id=<id>`.
- `FILTER metric=<metric> min=<int> max=<int> [sort=asc|desc]`
  Selects users whose latest value for the metric is in the inclusive range.
  Sorts by value then ID (ID ascending for both sort directions). Returns
  `FILTER id=<id> name=<name> metric=<metric> value=<value>` per match, or
  `EMPTY FILTER`.
- `LEADERBOARD metric=<metric> [top=<1..10>]`
  Averages integer measurements with non-negative floor division, ranks by
  descending average then ascending ID, and prints at most `top` (default 3)
  rows: `RANK rank=<n> id=<id> name=<name> avg=<avg>`. Empty: `EMPTY LEADERBOARD`.
- `REPORT id=<id>` prints one aggregate row:
  `REPORT id=<id> name=<name> age=<age> logs=<n> risk=<0..100> steps=<avg> sleep=<avg> nutrition=<avg> stress=<avg> exercise=<avg>`.
  Missing metric averages are reported as 0. Risk uses default ideals for
  missing sleep/steps: stress average + `abs(sleep-480)//60*5` +
  `max(0,8000-steps)//400`, clamped to 100.
- `ROLLBACK n=<1..64>` restores the state before the last `n` successful
  mutations. At most 64 snapshots are retained. Returns
  `OK ROLLBACK n=<n> users=<count>`; too many snapshots gives `ERR RANGE`.

## Error codes

`ERR SYNTAX` malformed line/token/integer/key; `ERR ARG` wrong/missing/unknown
key or invalid identifier/enum; `ERR RANGE` numeric or rollback bound;
`ERR NOT_FOUND` unknown user; `ERR EXISTS` duplicate ID; `ERR NO_RECORD` no
matching measurement; `ERR FULL` capacity exceeded.

Capacity is 100 users and 256 records per user.
