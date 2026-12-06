# ExpenseLedger v2 — Language-Agnostic CLI Specification

Line-protocol headless expense & analytics engine (all amounts are positive integers in cents, fitting within 53-bit safe integers).

## Commands
- `BUDGET <cat> <cents>`: Set/update positive budget (`cents > 0`). Prints `OK BUDGET <cat> <cents>`.
- `ADD <cat> <cents> <label>`: Add expense (`cents > 0`), assigns ascending ID from `1`, records undo action. Prints `OK ADD <id>`. If `<cat>` has a budget and active category spend strictly exceeds it (`spent > budget`), also prints `ALERT OVER_BUDGET <cat> <spent>/<budget>`.
- `DEL <id>`: Deactivate active expense by ID, records undo action. Prints `OK DEL <id>` or `ERR NOT_FOUND`.
- `UNDO`: Reverts the most recent `ADD` or `DEL`. Prints `OK UNDO ADD <id>` (re-deactivated) or `OK UNDO DEL <id>` (re-activated), or `ERR EMPTY_UNDO`.
- `RANGE <lo> <hi>`: Filters active expenses with `lo <= cents <= hi` (`lo > 0`, `hi >= lo`). Prints `RANGE <count> <sum> <min> <max>` (or `RANGE 0 0 0 0` when empty).
- `STATS`: Computes integer analytics on active expenses: `mean = total // count`, `median = sorted[n//2]` if odd else `(sorted[n//2 - 1] + sorted[n//2]) // 2`, `outliers = count(cents > 2 * mean)`. Prints `STATS <count> <total> <mean> <median> <outliers>` or `EMPTY`.
- `SUMMARY`: Prints `TOTAL <total> COUNT <active_count>`, then `CAT <cat> <spent> <budget_or_NONE>` for active categories (`spent > 0`) sorted lexicographically.
- `TOP <k>`: Prints up to `k` (`k > 0`) categories ordered by `(-spent, cat)` as `TOP <rank> <cat> <spent>`, or `EMPTY`.
- `LIST <cat>`: Prints active expenses in `<cat>` ordered by ascending ID as `ITEM <id> <cents> <label>`, or `EMPTY`.
- `QUIT`: Terminate cleanly with exit code `0`.

## Errors & Edge Rules
- Blank lines are ignored; tokens split on ASCII whitespace.
- Unknown command -> `ERR INVALID_CMD`.
- Wrong argument count, non-integer, non-positive values, or `lo > hi` -> `ERR BAD_ARG`.
- Exit code is always `0`.
