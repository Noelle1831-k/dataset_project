# Party Class Balancer

Input is a whitespace-tokenized line protocol; blank lines are ignored and EOF or `QUIT` exits 0.
Every class has a role: TANK, HEAL, DPS, or SUPPORT; a CLASS upsert may change role and numeric fields.
Numeric fields: power 0..1000, cost 0..1000, synergy 0..200. IDs are 1..16 alphanumeric/underscore characters.

- `CLASS id role power cost synergy` adds a class, or updates the three numeric fields of an existing class. Prints `OK ADD id` or `OK UPDATE id`.
- `REMOVE id` deletes a class. Prints `OK REMOVE id`.
- `UNDO` reverses the latest successful CLASS/REMOVE mutation. Prints `OK UNDO ACTION id`.
- `LIST [role]` prints `LIST n`, then n lines `- id role power cost synergy` sorted by ID.
- `TOP n` prints `TOP k id:rating ...`; rating = power*100 + synergy*10 - cost, descending rating then ascending ID.
- `PARTY budget size` chooses exactly size classes with total cost <= budget. Party score = total power + total synergy + role bonus (2 distinct roles 30, 3 roles 80, 4 roles 150). Ties prefer lower cost, then lexicographically smaller comma-joined IDs. Prints `PARTY score cost ids` or `PARTY NONE`.
- `STATS` prints count, role counts, totals and floor average power.

All malformed values or invalid state operations print `ERR CODE` on stdout and never change state. Codes: SYNTAX, CMD, ID, ROLE, RANGE, NOT_FOUND, EMPTY_HISTORY, ROSTER_FULL.
