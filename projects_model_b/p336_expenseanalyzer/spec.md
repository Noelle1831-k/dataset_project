# ExpenseAnalyzer — Model-B CLI Contract

Pure stdin to stdout. Blank lines are ignored. `EXIT` or EOF stops with status 0.
Each command emits one or more lines; invalid input emits exactly one `ERR <CODE>` line
and the session continues. All arithmetic is signed 64-bit integer arithmetic.

## Records
`REGISTER <id> <category> <amount_cents> <essential>` adds an expense.
- id/category: 1..16/1..24 ASCII alphanumerics plus `_` or `-`; case-sensitive.
- amount_cents: integer 1..100000000.
- essential: exactly `0` or `1`.
- duplicate id => `ERR CONFLICT`; capacity 2000 => `ERR LIMIT`.
Output: `OK REGISTERED <id>`

`UPDATE <id> <amount_cents>` changes amount. `OK UPDATED <id>`
`REMOVE <id>` deletes. `OK REMOVED <id>`
`INSPECT <id>` => `RECORD <id> <category> <amount> <essential>`
Missing id => `ERR NOT_FOUND`.

## Queries
`FILTER <category|*> <min> <max>` selects amount in the inclusive range, sorted by
amount ascending then id ascending. Emits `COUNT <n>`, each
`ITEM <id> <category> <amount> <essential>`, then `END`.
`LEADERBOARD <k>` ranks categories by summed spend descending, category ascending;
at most k rows. Emits `COUNT <n>`, each `RANK <r> <category> <total> <records>`,
then `END`.
`REPORT` emits fixed key/value integer metrics:
`REPORT count=<n> total=<t> mean=<m> median=<med> essential=<ec> optional=<oc> over=<o> budget=<b> status=<S>`.
Mean and median use non-negative floor division. For an even count the median is the
floor of the two middle values. `over` is 1 only when a budget is set and total exceeds
it. Status is `UNSET`, `UNDER`, `EXACT`, or `OVER`.

## Budget and history
`BUDGET <amount_cents>` sets a 0..1000000000 budget (0 clears it). `OK BUDGET <amount>`
Every successful REGISTER, UPDATE, REMOVE, or BUDGET first records a full state
snapshot. `ROLLBACK <n>` restores the state before the n most recent successful
mutations and discards those journal entries. Output `OK ROLLBACK <n>`. If history is
empty => `ERR EMPTY`; invalid n => `ERR ARGS`; n greater than history => `ERR ROLLBACK`.

## Syntax errors and codes
Wrong arity or malformed integer => `ERR ARGS`; bad identifier/category/value =>
`ERR DOMAIN`; unknown command or surplus text => `ERR SYNTAX`. Unknown exit form
is an ordinary error. No command ever changes the process exit code from 0.
