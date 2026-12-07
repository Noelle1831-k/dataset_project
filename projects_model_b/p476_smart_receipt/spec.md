# Smart Receipt CLI — Model-B specification

Input is a whitespace-delimited line protocol on stdin; output is canonical lines on stdout.
Blank lines are ignored. `EXIT` and `QUIT` terminate with status 0.

## Commands
- `REGISTER id=<id> merchant=<name> category=<CAT> amount=<cents> date=<YYYYMMDD>`
- `UPDATE id=<id> [merchant=<name>] [category=<CAT>] [amount=<cents>] [date=<YYYYMMDD>]`
- `REMOVE id=<id>`
- `ROLLBACK steps=<n>`
- `INSPECT id=<id>`
- `FILTER [category=<CAT>] [min=<cents>] [max=<cents>] [sort=id|amount|date|merchant] [order=asc|desc] [top=<n>]`
- `REPORT`
- `EXIT` / `QUIT`

## Canonical output
- Mutations: `OK REGISTER <id>`, `OK UPDATE <id>`, `OK REMOVE <id>`, `OK ROLLBACK <n>`
- Receipt row: `REC id=... merchant=... category=... amount=<dollars> date=<date>`
- Filter with no matches: `EMPTY`
- Report: `SUMMARY count=... total=... mean=... median=... p90=...`
  followed by `CATEGORY <CAT> count=... total=... bps=...` in CATEGORY order.
- Failures always print one `ERR <CODE>` line and keep running. Codes are `SYNTAX`, `BAD_ARG`,
  `EXISTS`, `NOT_FOUND`, `EMPTY`, `UNKNOWN`.

## Deterministic rules
All money is non-negative integer cents. Displayed dollars use floor cents and two remainder digits.
Amounts are `0..100000000`; dates are `20000101..21001231` and calendar-valid. Report mean and median
use non-negative integer floor division. p90 uses nearest rank `ceil(0.90*n)`. Category basis points use
floor `total*10000/grand_total` (zero grand total yields zero). FILTER ranges are inclusive. Rows sort by
the primary key, with `id` ascending as the final tie-break for both orders. `ROLLBACK` restores the
snapshot preceding the last n successful mutations; insufficient history returns `EMPTY` unchanged.
