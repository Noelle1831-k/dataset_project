# Financial Advisor — Deterministic CLI Spec

Pure stdin -> stdout. One command per line, whitespace tokenized. Blank lines ignored.
EOF or `QUIT` exits 0. Every invalid input prints `ERR <CODE>` and continues (exit 0).

## State model
- `tick` (start 0), `wealth` (firm cash in cents, start 0), `capacity` (max clients).
- Client: `id`, `name`, `risk` in 1..5, `capital` (cents, >=0), `goal` (cents, >=0),
  `alloc` list of 4 bucket basis points (cash, bond, equity, alt) summing to 10000,
  `score` integer 0..1000, `active` bool.
- History stack of recorded actions with full inverse snapshots (bounded to 64).

## Commands
`INIT <cash> <capacity>` — reset all state. cash >= 0, capacity 1..200.
`ADDCLIENT <id> <name> <risk> <capital> <goal>` — id is a positive int, unique; name
  has no spaces; risk 1..5; capital >= 0; goal >= 0. Returns `OK <id>`.
`ADVISE <id> <cash_bp> <bond_bp> <equity_bp> <alt_bp>` — allocations must be
  non-negative and sum exactly to 10000; client must exist and be active.
  score = base(risk alignment) + goal coverage + diversification bonus, clamped 0..1000.
  Returns `OK <id> <score>`.
`STEP <n>` — advance n ticks (1..1000). Each tick: capital grows by
  `capital * (1 + (equity_bp + alt_bp) * risk / 1000000)` using integer math,
  firm wealth += fee = score * capital / 100000. Returns `OK <tick> <wealth>`.
`UNDO` — revert the most recent mutating action (ADDCLIENT, ADVISE, STEP, DELCLIENT).
  Returns `OK UNDO <kind>` or `ERR EMPTY`.
`DELCLIENT <id>` — deactivate an existing active client. `OK <id>`.
`QUERY <id>` — print `CLIENT <id> <name> <risk> <active> <capital> <goal> <score>`
  and allocation line `ALLOC <c> <b> <e> <a>`.
`LIST [risk]` — print active clients as above ordered by id; optional risk filter.
`RANK <k>` — top-k active clients by score desc, then capital desc, then id asc.
`STATS` — `STATS <clients> <active> <avgscore> <totalcap> <wealth> <tick> <best> <worst>`
  (integer floor mean; best/worst are ids or `-`).
`STATE` — `STATE <tick> <wealth> <clients> <active> <capacity> <hist>`.

## Errors
`ERR ARGS` wrong token count / unparsable int.
`ERR SYNTAX` unknown command.
`ERR RANGE` numeric out of allowed bounds.
`ERR DUP` duplicate id.
`ERR NOTFOUND` unknown client id.
`ERR INACTIVE` client deactivated.
`ERR SUM` allocations do not sum to 10000.
`ERR CAP` capacity exceeded.
`ERR EMPTY` empty undo stack.
