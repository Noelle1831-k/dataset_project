# Code Quality Metrics Analyzer (Model-B)

Deterministic stdin/stdout analyzer for a registry of software projects. Every command is
one line. Blank lines are ignored; `EXIT` or `QUIT` ends the stream with status 0.

## Commands

- `REGISTER id=<id> complexity=<0..1000> duplication=<0..10000> coverage=<0..10000> style=<0..10000>`
- `UPDATE id=<id> field=<complexity|duplication|coverage|style> value=<integer>`
- `REMOVE id=<id>`
- `REPORT id=<id>`
- `FILTER field=<field> min=<integer> max=<integer>`
- `LEADERBOARD k=<positive integer>`
- `ROLLBACK steps=<positive integer>`
- `EXIT` / `QUIT`

Ids contain 1-16 ASCII letters, digits, or underscores. Coverage, duplication, and style
are basis points. Complexity is a normalized complexity index.

## Scoring

```
complexity_score = 10000 - complexity * 10
raw = coverage*35 + style*25 + (10000-duplication)*25 + complexity_score*15
score = raw // 1000
```

Grades: `excellent` at 850+, `healthy` at 700+, `watch` at 500+, otherwise `critical`.
Alerts are emitted in fixed order: `DUP` (duplication >= 3000), `COV` (coverage < 7000),
`STYLE` (style < 7500), `CMPLX` (complexity >= 750).

## Stable output and errors

Mutations are journaled before they commit. A rollback restores the snapshot before each
unwound mutation. `FILTER` lists projects by ascending id; `LEADERBOARD` sorts by score
descending, then complexity ascending, then id ascending. Invalid input never crashes and
always exits 0: `ERR BAD_ARGS`, `ERR BAD_VALUE`, `ERR NOT_FOUND`, `ERR EXISTS`,
`ERR EMPTY`, or `ERR UNKNOWN`.
