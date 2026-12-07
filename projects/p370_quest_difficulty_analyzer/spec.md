# Quest Difficulty Analyzer — CLI Spec

Pure stdin -> stdout line protocol. Blank lines ignored. `QUIT` or EOF exits 0.
All arithmetic is exact integer arithmetic (no floating point). Errors print
`ERR <CODE>` on stdout and the process continues (exit code stays 0).

## Commands

### INIT
`INIT` — reset store, history and counters to the empty baseline. Prints `OK INIT`.

### ADD
`ADD <id> <enemy_strength> <skills> <time_limit>`
- `id` is a non-empty token of `[A-Za-z0-9_-]`, not already present.
- `enemy_strength` integer `0..10000`; `skills` integer `0..100`; `time_limit` integer `1..10000`.
- Adds a quest in `ACTIVE` state with revision 0. Prints `OK ADD <id>`.
- Errors: `ERR ID_EXISTS`, `ERR BAD_ID`, `ERR BAD_ARGS`, `ERR RANGE`.

### UPDATE
`UPDATE <id> <enemy_strength> <skills> <time_limit>`
- Replaces all three parameters; increments revision; pushes an undo record.
- Prints `OK UPDATE <id> <revision>`.
- Errors: `ERR NO_ENTRY`, `ERR BAD_ARGS`, `ERR RANGE`.

### DELETE
`DELETE <id>`
- Marks the quest deleted (tombstoned, still undoable). Prints `OK DELETE <id>`.
- Errors: `ERR NO_ENTRY`.

### RATE
`RATE <id>` — prints `RATE <id> <difficulty> <grade>`
- difficulty integer formula (see below), grade in `{TRIVIAL,EASY,NORMAL,HARD,BRUTAL}`.
- Errors: `ERR NO_ENTRY`.

### QUERY
`QUERY [grade] [min_difficulty] [max_difficulty] [limit]`
- Either bare `QUERY` (all active quests) or 4 numeric/grade filters with optional `limit`.
  Accepted forms:
  - `QUERY`
  - `QUERY <grade|ANY> <min> <max> <limit>`
- Lists active quests sorted by difficulty descending, then id ascending.
  Prints `QUERY <count>` then `<id> <difficulty> <grade>` lines.
- Errors: `ERR BAD_ARGS`, `ERR BAD_GRADE`, `ERR RANGE`.

### UNDO
`UNDO [n]` — revert the last `n` state transitions (default 1). Prints `UNDO <applied>`.
- If fewer records exist, applies all available. Never errors.

### STATS
`STATS` — aggregate report over active quests.
- `STATS <count> <total_difficulty> <mean_difficulty> <median_difficulty> <max_difficulty> <min_difficulty>`
- `mean_difficulty` is floor(total / count) for count > 0, else 0.
- `median` is lower median (index `(count-1)//2` of ascending list).
- Grade histogram lines follow: `HIST <grade> <n>` for all five grades in fixed order.
- Prints `STATS 0 0 0 0 0 0` plus zero histogram when empty.

## Difficulty formula (exact integers)

```
risk     = enemy_strength * 3 + skills * 7
slack    = time_limit - 100
penalty  = 0            if slack >= 0
         = (-slack) * 2 if slack <  0
raw      = risk + penalty
difficulty = (raw + 5) // 10
```

Grade thresholds (`difficulty`):
- `0..19` TRIVIAL, `20..39` EASY, `40..59` NORMAL, `60..79` HARD, `>=80` BRUTAL.

Ties in QUERY sort: higher difficulty first, then id lexicographically ascending.

## Deterministic notes
No clocks, no RNG, no external I/O. Python floor division used only on
non-negative numerators, so it matches C/C++/JS truncation exactly.
