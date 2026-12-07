# Ancient Civilization Builder — CLI Spec

Pure stdin -> stdout, one command per line. Blank lines ignored. EOF or `QUIT` exits 0.
All arithmetic is exact integer (no floats). All errors print `ERR <CODE>` on stdout and keep exit code 0.

## State
Civilization has `turn` (int, starts 0), `gold` (int), `food` (int), `faith` (int), and a list of structures.
Structure fields: `id` (int, assigned from 1 upward, never reused), `kind` (HOUSE|TEMPLE|MARKET),
`level` (1..5), `workers` (0..99), `active` (bool, default true).

## Commands
- `INIT <gold> <food> <faith>` — reset entire state, turn 0, no structures. All three 0..1000000. Sets initialized.
- `BUILD <kind> <workers>` — errors `ERR NO_INIT` if not initialized, `ERR BAD_KIND`, `ERR BAD_ARGS`.
  Cost: HOUSE 20 gold, TEMPLE 35 gold+10 faith, MARKET 30 gold. If insufficient -> `ERR NO_GOLD` / `ERR NO_FAITH`.
  Output `OK <id>`.
- `UPGRADE <id>` — level < 5 required (`ERR MAX_LEVEL`), cost 15*level gold (`ERR NO_GOLD`). Output `OK <id> <level>`.
- `RAZE <id>` — deactivate structure (active=false). Re-raze -> `ERR INACTIVE`. Output `OK <id>`.
  A razed structure cannot be upgraded (`ERR INACTIVE`), workers contribute 0, and is excluded from LIST/RANK unless `ALL`.
- `STEP <n>` — advance n ticks, 1..100. Per tick, for each active structure: HOUSE gives +2 food and +1 gold
  per worker; TEMPLE gives +1 faith per worker and +1 gold; MARKET gives +3 gold per worker.
  Each tick consumes 1 food per 2 total workers (floor). If food would go below 0, food is set to 0 and
  `FAMINE` counter increments by 1. Output `OK <turn> <gold> <food> <faith>`.
  Ticks where turn % 5 == 0 are "golden ages": faith is doubled for that tick only (after income).
- `UNDO` — revert the last mutating command (BUILD/UPGRADE/RAZE/STEP). Up to 30 entries. If empty `ERR EMPTY_HISTORY`.
  Output `OK UNDO`; redo is not supported. INIT clears history.
- `LIST [ALL]` — `LIST` lists active structures sorted by id; `LIST ALL` includes razed. One line per structure:
  `<id> <kind> <level> <workers> <active 0|1>`. Terminated by `END <count>`.
- `RANK <k>` — top k active structures by score desc, tie-break id asc. Score = level*100 + workers*3
  (+50 if kind==TEMPLE, +20 if MARKET). k 1..100. Output `<id> <score>` per line then `END <count>`.
- `STATS` — prints `TURN <t>`, `GOLD <g>`, `FOOD <f>`, `FAITH <fa>`, `BUILT <n>`, `ACTIVE <n>`,
  `LEVELSUM <s>`, `WORKERS <w>`, `TOP <id> <score>` (best active, or `TOP -1 0`), `FAMINE <c>`, `END`.
- `QUIT` — exit 0.

## Errors
`ERR NO_INIT`, `ERR BAD_ARGS`, `ERR BAD_KIND`, `ERR NO_GOLD`, `ERR NO_FAITH`, `ERR NOT_FOUND`,
`ERR INACTIVE`, `ERR MAX_LEVEL`, `ERR EMPTY_HISTORY`, `ERR BAD_NUM`, `ERR UNKNOWN`.
Parsing: integers must match optional leading `-`, digits only; non-negative required where stated.
