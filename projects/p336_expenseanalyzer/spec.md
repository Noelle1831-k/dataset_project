# ExpenseAnalyzer — CLI Spec

Line protocol on stdin, one command per line, whitespace-separated tokens.
Blank lines are ignored. `QUIT` or EOF exits with code 0.
All money is integer cents. All output is ASCII, deterministic.

## State
- Budget limit `LIMIT` (cents, default 0 = unset).
- Entries keyed by integer `id` (monotonic from 1). Each entry:
  `id`, `kind` (`exp`|`inc`), `category` (lowercase word), `amount` (positive integer cents), `note` (optional single token).
- `undo` stack of at most 100 snapshots (full deep copy of entries + limit).

## Commands
1. `ADD <category> <amount> [note]` — create expense entry. Prints `OK <id>`.
2. `INCOME <category> <amount> [note]` — create income entry. Prints `OK <id>`.
3. `DEL <id>` — delete entry. Prints `OK <id>`.
4. `UPD <id> <amount>` — update amount of entry. Prints `OK <id>`.
5. `UNDO` — restore last mutation snapshot. Prints `OK <undo> <count>` where count = entries now.
6. `LIST [category]` — list entries sorted by id ascending; `LIST` covers all.
   Each line `E <id> <kind> <category> <amount> <note|->`. Ends with `END <n> <total>` (total = sum of listed amounts).
7. `TOP <k>` — top-k expenses by amount desc, then id asc. Lines `T <rank> <id> <category> <amount>`. Ends `END <k'>`.
8. `STATS` — report block:
   - `S income <sum>`
   - `S expense <sum>`
   - `S net <income-expense>`
   - `S count <n>`
   - `S avg <floor mean of expense amounts>`
   - `S median <integer median, low-middle when even>`
   - `S limit <limit>`
   - `S status <ok|over|unset>`
   - `S topcat <category> <expenseSum>` (highest expense sum, tie -> lexicographic smaller)
9. `BALANCE` — prints `BAL <net> <limit> <remaining> <status>`; remaining = limit - expense when limit set, else 0.

## Errors (stdout, exit 0)
- `ERR SYNTAX` — wrong token count / empty category / malformed integer.
- `ERR ARG` — amount <= 0, k <= 0, limit <= 0, or numeric out of range (> 10^9).
- `ERR NOTFOUND <id>` — DEL/UPD unknown id.
- `ERR STATE` — UNDO with empty history.
- `ERR LIMIT` — `LIMIT` used with bad argument (still `ERR ARG` for non-positive).

## Extra command
`LIMIT <cents>` — set budget limit; prints `OK <limit>`. Setting to 0 prints `ERR ARG`.

## Determinism
No floats anywhere. Mean and median via integer floor division on non-negative values.
Tie-breaking is fully specified above.
