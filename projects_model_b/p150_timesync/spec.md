# TimeSync Line Protocol

All input is read from stdin, one command per line. Blank lines are ignored.
Every valid mutation returns one deterministic confirmation line. Invalid
input returns an `ERR <CODE>` line and processing continues. `EXIT` or `QUIT`
prints `BYE` and exits zero; end-of-file also exits zero.

Tokens are separated by ASCII whitespace. Task identifiers are canonicalized
to uppercase, must contain only letters, digits, `_` or `-`, and are at most
16 characters. Titles contain letters, digits, `_`, `.` or `-`, are at most 24
characters, and preserve their original case.

## State

A task has `id`, `title`, `priority` (1..5), `duration` (1..240 minutes),
`start` (0..1439), `end = start + duration <= 1440`, `status` (`OPEN` or
`DONE`) and `progress` (0..100). New tasks are `OPEN` with progress zero.
The integer productivity score is:

    score = progress * (6 - priority) + (50 when DONE else 0)

`UPDATE ... status=DONE` forces progress to 100 after all supplied updates.
Updates are atomic: any invalid field rejects the whole command.

## Commands

- `REGISTER <id> <title> <priority> <duration> <start>`
  Creates a task. Output: `OK REGISTER <id>`.
- `UPDATE <id> <field>=<value> [...]`
  Fields: `title`, `priority`, `duration`, `start`, `status`, `progress`.
  Output: `OK UPDATE <id>`. At least one field is required.
- `REMOVE <id>` removes one task. Output: `OK REMOVE <id>`.
- `ROLLBACK <n>` undoes the newest `n` successful mutations. It restores a
  complete state snapshot, so identifier reuse after removal behaves exactly
  as it did before the undone operations. Output: `OK ROLLBACK n=<n>`.
  A count larger than the journal returns `ERR RANGE`; zero is a no-op.
- `FILTER [key=value ...]` returns matching tasks sorted by `start` then `id`.
  Keys: `status`, `priority`, `min_priority`, `max_priority`, `min_score`,
  `max_score`, `start_from`, `start_to`, `title`. All predicates are ANDed.
  Output starts with `FILTER total=<n>` followed by zero or more rows:
  `ROW <id> <title> <priority> <duration> <start> <end> <status> <progress> <score>`.
- `LEADERBOARD <k>` returns at most `k` (0..100) tasks, ordered by score
  descending, priority descending, start ascending, then id ascending.
  Output starts with `LEADERBOARD n=<n>` then `RANK <rank> <id> <score>`.
- `REPORT` prints `REPORT count=<n> open=<n> done=<n> total_duration=<n>
  mean_score=<n> median_score=<n> p90_score=<n> completion_bp=<n>`.
  Mean uses floor division. Median of an even population is the floor of the
  average of the two middle scores. P90 uses the nearest-rank index
  `ceil(0.9*n)-1`. Completion basis points are `done*10000/count`, or zero
  for an empty schedule.
- `EXIT` / `QUIT` prints `BYE`.

## Error codes

`ERR SYNTAX` (wrong arity), `ERR ARG` (bad type/range/key), `ERR EXISTS`,
`ERR NOT_FOUND`, `ERR RANGE`, `ERR COMMAND`, `ERR INTERNAL`.
