# Fantasy Pet Trainer — Model B CLI Contract

Line-oriented stdin to stdout engine. Blank lines are ignored. Commands are case-insensitive.
All numeric state is integer-only; there are no timers, random values, or external files.

## Commands

- `REGISTER <id> <species> <power> <speed> <bond>`
  Creates a pet. id is 1..16 lowercase alnum/underscore. species is dragon, unicorn, or phoenix.
  Stats are integers 0..10000. Output: `OK REGISTER <id> total=<sum>`.
- `TRAIN <id> <skill> <amount>`
  skill is power, speed, or bond. amount is 1..1000. The stat is clamped at 10000.
  Output: `OK TRAIN <id> <skill>=<value>` and ` MILESTONE` when the value newly reaches 9000.
- `REMOVE <id>` deletes a pet. Output: `OK REMOVE <id>`.
- `ROLLBACK <n>` restores the state before the last n state-changing commands.
  n is 1..512. If insufficient journal entries: `ERR NO_HISTORY`.
- `FILTER <species|all> <stat> <eq|ge|le|gt|lt> <value>`
  stat is power, speed, bond, or total. Results sort by total descending, then id ascending.
  Output: `OK FILTER count=<n> ids=<comma-list-or-dash>`.
- `LEADERBOARD <k>` top k sorted by total descending, then id ascending (k 1..1000).
  Output: `OK LEADERBOARD count=<n> entries=<id:total-comma-list-or-dash>`.
- `REPORT` aggregate statistics:
  `REPORT count=<n> sum=<s> mean=<m> median=<md> p90=<p> outliers=<o> leader=<id-or-dash>`.
  p90 uses sorted index `((n-1)*9)//10`; outliers are totals strictly above `2*mean`.
- `EXIT` or `QUIT` ends with status 0 and emits nothing.

## Errors

Every invalid input prints one `ERR <CODE>` line and keeps exit status 0. Codes:
`SYNTAX`, `ID`, `SPECIES`, `SKILL`, `NUMBER`, `RANGE`, `DUPLICATE`, `NOT_FOUND`,
`NO_HISTORY`, `COMMAND`. A failed mutation records no journal entry.
