# Financial Scheduler — Line Protocol Spec (Model B)

Reads lines from stdin, writes one or more canonical lines to stdout, always exits 0.
Blank lines and lines beginning with `#` are ignored. `EXIT` and `QUIT` stop the engine.
All money values are integer cents; all ratios are integer basis points. No floats.

## Entity

`id=<1..16 chars>` (starts with a letter), `kind=<income|expense>`, `name=<1..24 chars>`,
`amount=<1..100000000>` cents, `day=<1..31>`, `cycle=<monthly|once>`,
`month=<0..12>` (must be `0` for monthly, `1..12` for once), `status=<active|suspended>`.

Canonical row:
`id=<id> kind=<kind> name=<name> amount=<n> day=<n> cycle=<c> month=<n> status=<s>`

## Commands

`REGISTER id=<id> kind=<k> name=<n> amount=<a> day=<d> cycle=<c> [month=<m>] [status=<s>]`
- Requires `id kind name amount day cycle`; optional keys default to `month=0`, `status=active`.
- Duplicate id -> `ERR E_DUP`. Unknown/duplicate key -> `ERR E_SYNTAX`. Missing key -> `ERR E_ARG`.
- Output: `OK REGISTER id=<id> total=<count>`

`UPDATE id=<id> field=<f> value=<v>` where `f` in `name amount day cycle month status`.
- Unknown field -> `ERR E_ARG`; missing id -> `ERR E_NOTFOUND`; invalid resulting invariant -> `ERR E_RANGE`/`ERR E_TYPE`.
- Validation is atomic: a rejected update leaves the entity unchanged.
- Output: `OK UPDATE id=<id> field=<f> value=<v>`

`REMOVE id=<id>` -> `OK REMOVE id=<id> total=<count>`; missing id -> `ERR E_NOTFOUND`.

`ROLLBACK n=<k>` restores the registry snapshot taken before the k-th most recent mutation
(register/update/remove), undoing that mutation and all later ones.
- `k < 1` or `k >` journal depth -> `ERR E_RANGE`; depth 0 -> `ERR E_EMPTY`.
- Output: `OK ROLLBACK steps=<k> total=<count>`

`FILTER [kind=<any|income|expense>] [cycle=<any|monthly|once>] [status=<any|active|suspended>]`
`[min=<c>] [max=<c>] [sort=<id|amount|day|name>] [order=<asc|desc>] [limit=<k>]`
- Defaults: `kind=any cycle=any status=any min=0 max=9223372036854775807 sort=id order=asc limit=0`, `limit=0` means unlimited.
- Amount bounds are inclusive. Sorting ties break by `day` ascending then `id` ascending, in both orders.
- Output: `COUNT <matched>` then `ROWS <shown>` then one canonical row per shown entity.

`LEADERBOARD k=<1..50> [kind=<expense|income>]` (default kind `expense`).
- Ranks `active` entities only, by `amount` descending, tie `day` ascending, tie `id` ascending.
- Empty registry -> `ERR E_EMPTY`; no matches -> `TOP 0`.
- Output: `TOP <n>` then `RANK <i> id=<id> amount=<n> day=<n>` for i starting at 1.

`REPORT month=<1..12> horizon=<1..31> budget=<0..1000000000000>`
- Considers `active` entities whose scope includes the month: `monthly` always, `once` only when `month` equals the reported month.
- `INCOME`/`EXPENSE`/`COUNT` include entities due on days `1..horizon`.
- `RATIO = expense*10000/income` floor; if income is 0 it is 10000 when expense > 0 else 0.
- Shortfall: balance starts at `budget`; for day 1..horizon apply that day's incomes, then expenses;
  the first day with balance `< 0` is reported, else 0.
- `ALERT = CRITICAL` when shortfall > 0, else `TIGHT` when ratio `>= 9000`, else `SAFE`.
- Output lines in order: `INCOME <n>`, `EXPENSE <n>`, `NET <n>`, `RATIO <bp>`, `COUNT <n>`, `SHORTFALL <day>`, `ALERT <level>`.

## Errors

`ERR E_CMD | E_SYNTAX | E_TYPE | E_RANGE | E_ARG | E_DUP | E_NOTFOUND | E_EMPTY`

Errors print exactly one line, never mutate state, and keep the process alive with exit code 0.
Numeric values accept an optional leading `-` only; `+`, spaces and non-digits are `E_TYPE`.
