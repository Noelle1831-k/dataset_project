# ExpensePlanner — Model-B line protocol

All state is in memory. Input is UTF-8 lines on stdin; output is canonical lines on
stdout. Blank lines are ignored. `EXIT`, `QUIT`, or EOF terminates with status 0.
Every invalid command prints an `ERR` line and leaves state unchanged.

## Canonical values
- `id`: integer 1..1000000000, unique across live expenses.
- `period`: `YYYY-MM`, year 2000..2100, month 01..12.
- `category`: 1..24 ASCII letters/digits/`_`/`-`, first character a letter; normalized lowercase.
- `amount`, `limit`, filter bounds: integer cents 0..1000000000.
- `day`: integer 1..31. `essential`: 0 or 1.
- `steps`: integer 1..1000.

## Commands
- `BUDGET <period> <limit>` — set/replace the period limit; prints `OK BUDGET <period> <limit>`.
- `ADD <id> <period> <category> <amount> <day> <essential>` — insert; prints `OK ADD <id>`.
- `UPDATE <id> <amount> <day> <category> <essential>` — replace mutable fields; prints `OK UPDATE <id>`.
- `REMOVE <id>` — delete; prints `OK REMOVE <id>`.
- `FILTER <period> [category=..] [min=..] [max=..] [sort=id|amount|day] [order=asc|desc] [limit=N]`
  — prints one `ROW <id> <category> <amount> <day> <essential>` per match, or `NONE`.
  Bounds are inclusive. Ties always break by ascending id, even for descending order.
- `REPORT <period>` — prints a fixed metric block (see formatters in `metrics.py`).
- `ROLLBACK <steps>` — undo up to `steps` newest mutations, printing `UNDO <kind> <key>` per undo,
  then `OK ROLLBACK <actual>`. Kinds are `BUDGET`, `ADD`, `UPDATE`, `REMOVE`.

## Error codes
`ERR SYNTAX`, `ERR TYPE <field>`, `ERR RANGE <field>`, `ERR DUPLICATE <id>`,
`ERR NOTFOUND <id>`, `ERR ARG <key>`.

## Arithmetic
Everything is non-negative integer cents. Utilization is floor `total * 10000 / limit`.
Median is the middle value (odd count) or floor average of the two middle values (even).
P90 uses the nearest-rank rule with index `ceil(9*n/10)-1` on the ascending amount list.
No floating point, clock, randomness, or external I/O is used by the engine.
