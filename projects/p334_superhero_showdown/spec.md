# Superhero Showdown CLI Specification

The engine reads whitespace-separated commands from standard input. Blank lines
are ignored, `QUIT` and end-of-file both terminate with status 0. Invalid input
prints `ERR <CODE>` and never aborts the session. IDs and names are 1-16 chars
from `[A-Za-z0-9_]`. All arithmetic is exact integer arithmetic.

## Commands

- `INIT` — clear every hero, statistic, and undo snapshot. Output `OK INIT`.
- `ADD <id> <name> <power> <energy>` — create an active hero. Power is
  `0..9999`, energy is `0..999`. IDs are unique. Output `OK ADD <id>`.
- `TRAIN <id> <dPower> <dEnergy>` — add signed deltas and require the resulting
  values to remain in range. Output `OK TRAIN <id> <power> <energy>`.
- `FIGHT <attacker> <defender>` — resolve a deterministic combo duel. Combo
  rounds are the number of full 10-energy chunks available, capped at 5.
  `strike = power*10 + energy*3 + combo*40 + streak*30`;
  `guard = defenderPower*8 + defenderEnergy*2 + 120`.
  The attacker wins only when `strike > guard`. The winner gains score and a
  streak; the loser loses energy and a streak and gains a loss. A hero with
  three losses is knocked out (`active=0`). Output
  `OK FIGHT <winner> <damage> <attackerEnergy> <defenderEnergy>` with an
  optional ` KO <id>` suffix.
- `UNDO <steps>` — restore the state before up to the requested number of
  mutating commands. Output `OK UNDO <restored>`.
- `REPORT TOP <k>` — rank active heroes by score descending, then wins,
  power, and ID ascending. Output `TOP <n>` then `RANK <pos> <id> <name> <score>`.
- `REPORT HERO <id>` — output
  `HERO <id> <name> <power> <energy> <wins> <losses> <score> <streak> <active>`.
- `REPORT RANGE <lo> <hi>` — list active heroes whose power is in the inclusive
  range, sorted by ID. Output `RANGE <n>` then `ITEM <id> <name> <power> <score>`.
- `REPORT STATS` — output
  `STATS <active> <powerTotal> <powerAvg> <scoreTotal> <bestId> <bestScore>`.

## Error Codes

`ARG`, `RANGE`, `DUP`, `FULL`, `NO_HERO`, `SAME_HERO`, `EXHAUSTED`, `INACTIVE`,
`MODE`, `CMD`. Error replies always exit successfully.
