# Strategic Domination CLI Specification

Pure stdin to stdout. Blank lines are ignored. `QUIT` or EOF exits with code 0.
Every invalid input prints one `ERR <CODE>` line and the session continues.

## State
`INIT <n>` (1 <= n <= 200) resets the world to n provinces, player province 1,
enemy provinces 2..n, gold 800, manpower 400, turns 0 and clears history.
Province i has terrain by `(i-1) % 3` in PLAIN, HILL, FOREST; value
`3 + (i*5) % 7`; fort 0; garrison 10 for province 1, otherwise
`4 + (i*7) % 9`. Owners are P (player) and E (enemy).

## Commands
- `RECRUIT <id> <units>`: player province only. Cost 3 gold and 2 manpower per
  unit. Garrison may not exceed `20 + 3*value`. Reply
  `OK RECRUIT <id> <garrison> <gold> <manpower>`.
- `ATTACK <from> <target> <units>`: player province attacks a different enemy
  province and must keep at least one unit at home. Attack power is
  `units * ATK[terrain] + 5*value`, defense is
  `garrison * DEF[terrain] + 30*fort`, where ATK = [100,110,80] and
  DEF = [100,130,120]. If power > defense the target is captured with
  `max(1, units - defense//150)` survivors, its fort becomes 0 and it is owned
  by P. Otherwise the defender loses `attack_power//150` troops, minimum one,
  but keeps at least one. Both cases consume all attacking units and increment
  turns. Reply `ATTACK WIN <target> <garrison> <from_remaining>` or
  `ATTACK LOSS <target> <garrison> <from_remaining>`.
- `FORTIFY <id> <points>`: player province only. Cost 5 gold per point,
  total fort may not exceed 100. Reply `OK FORTIFY <id> <fort> <gold>`.
- `UNDO`: restore the most recent pre-mutation snapshot. Reply
  `OK UNDO <turns>`. Empty history is `ERR NOUNDO`.
- `QUERY ID <id>`: `PROV <id> <owner> <terrain> <garrison> <fort> <value> <score>`.
- `QUERY OWNER <P|E>` and `QUERY TERRAIN <PLAIN|HILL|FOREST>`:
  `LIST <count> <ids...>` in ascending id order.
- `RANK <k>`: all provinces ranked by score descending, id ascending; score is
  `20*value + 3*garrison + 4*fort + (owner==P ? 30 : 0)`. Prints up to k
  `RANK <id> <score> <owner>` lines.
- `STATS`: `STATS <turns> <gold> <manpower> <owned> <enemy> <troops> <forts> <avg_score>`
  where avg_score is the non-negative integer floor mean over all provinces.

## Errors
`SYNTAX`, `ARG`, `STATE`, `ID`, `OWN`, `TROOPS`, `GOLD`, `MANPOWER`,
`CAPACITY`, `LIMIT`, `SELF`, `TARGET`, `NOUNDO`.
