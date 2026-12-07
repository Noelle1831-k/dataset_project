# Vendor Management System (Model-B)

Line protocol on stdin/stdout. Blank lines ignored. `EXIT`/`QUIT`/EOF ends with code 0.
Every command prints exactly one `OK ...` or `ERR <CODE> ...` status line, then optional payload lines.

## Commands
- `REGISTER id=<vid> name=<nm> tier=<1..4> category=<cat> spend=<0..10000000>`
- `UPDATE <vid> [name=] [tier=] [category=] [spend=] [status=ACTIVE|PROBATION|SUSPENDED] [reason=]`
- `REMOVE <vid>`
- `RATE <vid> score=<0..100>`
- `ROLLBACK n=<1..>`
- `FILTER <field> <op> <value> [sort=<key>] [dir=asc|desc] [limit=<n>]`
- `REPORT [group=status|tier|category] [top=<k>]`

## Derived integers (no floats anywhere)
- `perf` = floor(mean of ratings), 0 when unrated
- `risk` = min(100, tier_risk + min(30, spend // 50000) + (100 - perf) // 4), tier_risk = 5/12/20/30

## Error codes
`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR NOT_FOUND`, `ERR DUPLICATE`, `ERR POLICY`, `ERR EMPTY`, `ERR ROLLBACK`.
