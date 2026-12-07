# BudgetOptimizerLiteEZ — Model-B CLI Contract

All amounts are integer cents. Usage is `spent * 10000 // limit` in basis points.
Status is `UNDER` below 8000, `NEAR` from 8000 through 10000 inclusive, `OVER` above 10000.
Lines are whitespace tokens; malformed input yields `ERR <CODE>` and processing continues.

## Commands
- `CREATE id=<id> cat=<category> limit=<positive int>` -> `OK CREATE id=... limit=... usage_bp=... status=...`
- `SPEND id=<id> amount=<positive int>` -> `OK SPEND id=... spent=... usage_bp=... status=...`
- `UPDATE id=<id> limit=<positive int>` -> `OK UPDATE id=... limit=... spent=... usage_bp=... status=...`
- `REMOVE id=<id>` -> `OK REMOVE id=... removed=<total removed>`
- `FILTER [cat=..] [status=UNDER|NEAR|OVER] [min_usage=n] [max_usage=n] [sort=id|usage|limit|spent] [order=asc|desc] [top=k]`
  -> `OK FILTER count=<matched> shown=<shown>` plus `ROW id=.. cat=.. limit=.. spent=.. usage_bp=.. status=..`.
  Sorting ties are resolved by ascending id; `top` truncates output but not the matched count.
- `REPORT` -> lines `OK REPORT`, `TOTAL`, `MEAN`, `MEDIAN`, `P90`, `OUTLIERS`, `STATUS`, `TOP`.
- `ROLLBACK [n=<positive int>]` defaults to one and -> `OK ROLLBACK undone=<n> journal=<remaining>`.
- `EXIT`, `QUIT` or EOF stop with exit code 0.

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY`, `ERR RANGE`.
Limits and amounts are in `1..1000000000`; ids are 1..24 alphanumeric/underscore bytes;
categories are 1..16 alphanumeric/underscore/hyphen bytes. Unknown/duplicate keys are syntax errors.
