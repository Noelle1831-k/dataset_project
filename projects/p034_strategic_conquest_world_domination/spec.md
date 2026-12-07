# Strategic Conquest: World Domination

Deterministic stdin/stdout strategy engine. Blank lines are ignored, `QUIT` prints `OK QUIT` and exits 0,
and invalid commands print one `ERR <CODE>` line while the session continues.

## World

Seven connected territories exist: Aegean, Balkan, Anatolia, Levant, Mesopotamia, Arabia, Nile.
Owners are `P1`, `A1`, and `A2`. Each territory has integer troops, defense, income and terrain.
Terrains are PLAIN, FOREST, COAST, MOUNTAIN with defense bonuses 1, 3, 2, 5.

## Commands

- `INIT <scenario>`: scenario 1..3; resets the world, history and turn counter.
- `MARCH <from> <to> <troops>`: P1 attack/move to an adjacent territory, leaving at least one troop.
- `RECRUIT <territory> <troops>`: P1 spends 3 gold per troop, at most 50 troops per call.
- `FORTIFY <territory> <points>`: P1 spends 5 gold per point, defense capped at 60, at most 10 points.
- `STEP`: increments the turn, pays income to every owner, then resolves at most one deterministic AI attack per AI owner.
- `UNDO`: restores the complete state before the most recent successful mutation.
- `REPORT <kind> ...`: `STATE [owner]`, `EVAL [owner]`, `STATS`, `TERRITORY <id>`,
  `OWNER <owner>`, `ADJACENT <id>`, `PATH <from> <to>`, or `RANK [limit]`.

## Battle rule

Attack power is `troops * 100 + source_income * 2 + (turn % 3) * 4`.
Defense power is `defender_troops * 100 + defense * 13 + terrain_bonus * 9 + (turn % 2) * 3`.
The attacker captures only when attack power is strictly greater. A capture moves surviving troops
(`troops - defender_troops / 2`, minimum 1) into the target. A repelled attack removes `troops / 4`
defenders (minimum one defender remains) and consumes the sent troops.

## Score and ranking

`score = territories * 120 + troops * 3 + income * 9 + defense * 2 + gold / 2` using floor division.
Owners rank by score descending, territories descending, then owner name ascending.

## Reports

- `STATE`: header line `STATE turn=... scenario=... max_turns=...`, one `F ...` line per requested owner,
  then one `T ...` line per territory in ascending id order.
- `EVAL`: `EVAL owner=... score=... territories=... troops=... income=... gold=...`.
- `STATS`: global totals, integer median troop count, and strongest territory.
- `TERRITORY`, `OWNER`, `ADJACENT`, `PATH`, `RANK`: deterministic one-line headers and records.

All arithmetic is integer-only. All errors leave state unchanged and every case exits 0.
