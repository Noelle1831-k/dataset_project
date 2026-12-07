# Monster Encyclopedia (Model B)

A deterministic stdin/stdout line engine. Commands are whitespace separated and
arguments use `key=value`. Blank lines are ignored; `EXIT` and `QUIT` stop with
status 0. Every malformed or rejected request prints one `ERR <CODE>` line and
keeps the session alive.

## Commands

- `REGISTER id= name= element= hp= atk= def= reward=` creates a record.
- `UPDATE id= field= value=` changes name, element, hp, atk, def, or reward.
- `DEFEAT id=` marks a living monster defeated exactly once.
- `INSPECT id=` prints the full canonical record.
- `FILTER [field= value=] [sort=] [order=] [topk=]` filters and sorts records.
- `ROLLBACK n=` restores the state before the last N mutations.
- `REPORT` prints aggregate and robust statistics.

Fields `hp` 1..9999 and `atk`, `def`, `reward` 0..999 are integers. IDs are
1..9999. Elements: fire, water, earth, air, dark, light. Names are 1..24 token
characters without `=`. Tier is derived: reward >= 50 boss, >= 20 elite,
otherwise normal. Filter order defaults to asc and topk defaults to 20; sort
defaults to id. Reports use non-negative integer floor division and the lower
median for even counts.

Record line: `MONSTER id=... name=... element=... hp=... atk=... def=...
reward=... tier=... defeated=0|1`.
