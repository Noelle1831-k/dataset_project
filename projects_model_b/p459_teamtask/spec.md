# TeamTask Model-B Specification

TeamTask is a deterministic stdin/stdout task-management engine. Each non-blank
input line is one command; unknown or malformed commands print `ERR <CODE>` and
never terminate the process. `EOF`, `EXIT` and `QUIT` end the engine with code 0.

## Domain
A task has `id`, `owner`, integer `priority` 1..5, integer `points` 0..1000,
integer `due` 0..365 and `status` in TODO, DOING, REVIEW, DONE. Identifiers are
1..32 alphanumeric/underscore/hyphen tokens. Status moves are restricted to
TODO->DOING, DOING->TODO/REVIEW, REVIEW->DOING/DONE, DONE->REVIEW; a no-op
status change is rejected.

## Commands
- `CREATE id owner priority points due`
- `UPDATE id field=value [field=value ...]` with owner, priority, points, due,
  status; the whole update is atomic.
- `REMOVE id`
- `FILTER status min_priority` where status may be `ANY`; output tasks sorted by
  priority descending, due ascending, id ascending, followed by `COUNT n`.
- `DASHBOARD owner` prints tasks, open/done counts, points, completion basis
  points (done*10000//tasks), lower median and nearest-rank P90.
- `LEADERBOARD k` ranks owners by done points, done count, then owner, followed
  by `COUNT actual`.
- `ROLLBACK n` restores the state before each of the last n successful mutations.

## Errors
`ERR CMD`, `ERR ARGS`, `ERR SYNTAX`, `ERR RANGE`, `ERR NAME`, `ERR EXISTS`,
`ERR NOTFOUND`, `ERR STATUS`, `ERR STATE`, `ERR EMPTY`. Every error exits 0.
