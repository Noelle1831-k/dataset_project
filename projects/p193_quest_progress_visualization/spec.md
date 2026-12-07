# Quest Progress Visualization

Pure stdin/stdout quest tracker. Blank lines are ignored. Commands are case-insensitive; arguments are whitespace-separated integers.

- `INIT` clears quests and history.
- `ADD <id> <target> <reward> <priority>` creates an active quest.
- `UPDATE <id> <target> <reward> <priority>` updates quotas; progress is clamped to target.
- `ACT <id> <amount>` adds progress and auto-completes at target.
- `REMOVE <id>` deletes a quest.
- `UNDO` restores the complete state before the last mutating command.
- `VIEW <mode> [arg]` supports `id <id>`, `all`, `active`, `done`, `rank <k>`, and `stats`.

Outputs use exact integer percentages: `pct = progress * 100 / target` (floor, non-negative). Ranking is percentage descending, priority descending, id ascending. Errors print `ERR <CODE>` and never terminate the session.
