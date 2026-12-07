# Expense Analyzer Pro (Model-B cohort)

Headless stdin -> stdout line protocol. One command per line, blank lines and
`#` comments ignored, `EXIT`/`QUIT`/EOF terminate with status 0.

## Grammar
    REGISTER <id> <category> <cents> <day>
    UPDATE   <id> <category> <cents> <day>
    REMOVE   <id>
    BUDGET   <category> <cents>
    ROLLBACK <n>
    REPORT   [category=<c>] [day_min=n] [day_max=n] [min_cents=n] [max_cents=n] [horizon=n]
    LEADERBOARD <k>
    EXIT | QUIT

## Constants
id 1..999999, category `[a-z][a-z0-9_]{0,15}`, cents 0..100000000,
day 1..31, k 1..64, horizon 1..365. All arithmetic is integer: utilisation
uses floored basis points `spent*10000//budget`, shares likewise, forecast uses
`total*horizon//basis_days` with `basis_days = max(day)` in scope.

## Mutations and journal
REGISTER/UPDATE/REMOVE/BUDGET push a full state snapshot on the journal (bounded
at 96 entries, oldest dropped). ROLLBACK n restores the snapshot n steps back and
discards those n entries. TOTAL counters are recomputed after every mutation.

## Output
    OK REGISTERED id=<id> category=<c> cents=<n> day=<n> count=<n>
    OK UPDATED id=<id> category=<c> cents=<n> day=<n> count=<n>
    OK REMOVED id=<id> count=<n>
    OK BUDGET category=<c> cents=<n>
    OK ROLLBACK applied=<n> journal=<n>
    ERR <CODE>

REPORT emits `REPORT ...`, one `CATEGORY ...` line per category (sorted by name),
zero or more `ALERT ...` lines, one `FORECAST ...`, one `OUTLIERS ...`, `END`.
LEADERBOARD emits a header, ranked rows (spend desc, name asc) and `END`.

## Error codes
UNKNOWN_CMD, ARG_COUNT, ARG_SHAPE, BAD_ID, BAD_CATEGORY, BAD_AMOUNT, BAD_DAY,
BAD_NUMBER, BAD_KEY, BAD_RANGE, DUP_ID, NOT_FOUND, FULL, JOURNAL_RANGE, EMPTY.
Every error prints one line and the process keeps running (exit code always 0).
