# p163_media_file_renamer — Line Protocol Spec

Media catalogue with bulk pattern renaming, snapshot undo, ranking and stats.
Reads commands from stdin, one per line, writes results to stdout. Blank lines are
ignored. `QUIT` or EOF terminates with exit code 0. Unknown commands print
`ERR CMD`. Every rejected command prints exactly one `ERR <CODE>` line and leaves
the catalogue unchanged. Integers only (no floats, no rounding).

## Record
`id` (1..16 chars, `[A-Za-z0-9._-]`), `name` (1..60 chars, same alphabet, unique),
`kind` in `{IMG,VID,AUD}`, `dur` 0..86400000 ms, `size` 0..10485760 KB,
`date` 19700101..21001231.

## Commands
- `ADD <id> <name> <kind> <dur> <size> <date>` -> `OK ADD <id> <count>`
  Errors: `ARG` (arity / non-integer), `ID`, `NAME`, `KIND`, `RANGE`, `DUP` (id or name).
- `UPD <id> <field> <value>` -> `OK UPD <id> <count>`; field in
  `name|kind|dur|size|date`. Errors: `ARG`, `NOID`, `FIELD`, plus field validators.
- `DEL <id>` -> `OK DEL <id> <count>`. Errors: `ARG`, `NOID`.
- `UNDO [n]` -> `OK UNDO <n> <count>`; n in 1..32 (default 1).
  Errors: `ARG`, `RANGE`, `EMPTY` (fewer than n snapshots).
- `RENAME <prefix> <suffix> <start> <step> <kind>` -> `OK RENAME <count> <last_index>`
  (count 0 gives last_index -1). `-` denotes an empty prefix/suffix. Files whose
  kind matches (`ALL` or one kind) are processed in ascending id order; the i-th
  match becomes `prefix + stem + "_" + (start + i*step) + suffix + ext` where
  `stem`/`ext` split the current name at the last `.` (no dot => ext is empty).
  Errors: `ARG`, `ID` (prefix/suffix alphabet), `RANGE` (start 0..100000,
  step 1..1000, final name length <= 60), `KIND`, `CONFLICT <name>` when a new
  name equals the name of an unmatched file or duplicates another new name.
- `LIST <kind> <min_size> <max_size>` -> `OK LIST <count>` then one line per file
  in ascending id order: `FILE <id> <name> <kind> <dur> <size> <date>`.
  Errors: `ARG`, `KIND`, `RANGE` (min>max or outside 0..10485760).
- `RANK <k> <key>` -> `OK RANK <count>` then `R <rank> <id> <name> <value>`;
  key `size`/`dur` descending, `date`/`name` ascending, ties by ascending id,
  k in 1..100. Errors: `ARG`, `RANGE`, `KEY`.
- `STATS` -> `OK STATS <count> <total_size> <total_dur> <mean_size> <median_dur>
  <img> <vid> <aud> <oldest_date> <newest_date>`; mean_size is floor division,
  median_dur is the lower median (index `(count-1)/2` of sorted durations),
  empty catalogue prints zeros.
