# Sniper Squad Showdown — CLI protocol

Deterministic, tick-based covert-mission engine. Line oriented stdin -> stdout.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
Every malformed or illegal input prints a single `ERR <CODE>` line and keeps
running; the process never crashes.

## Commands

### INIT <mission> <difficulty> <tickLimit>
Resets the whole world. mission matches `[A-Za-z0-9_]{1,16}`, difficulty 1..5,
tickLimit 1..10000. Status becomes `ACTIVE`.
Output: `OK INIT <mission> <difficulty> <tickLimit>`

### RECRUIT <sniperId> <skill> <rifle> <x> <y>
sniperId `[A-Za-z_][A-Za-z0-9_]{0,11}`, skill 1..100, rifle in
`M24|AWM|SR25`, x,y 0..999. Ammo starts at `5 + skill/20`.
Duplicate id -> `ERR DUP`. Bad range -> `ERR DOMAIN`.
Output: `OK RECRUIT <id> <rifle>`

### TARGET <targetId> <x> <y> <value> <armor>
targetId same shape as sniperId, x,y 0..999, value 1..10000, armor 0..100.
Output: `OK TARGET <id>`

### PLAN <sniperId> <targetId> <approach>
approach in `STEALTH|ASSAULT`. One plan per sniper; a new plan replaces the old.
prep = riflePrep + (STEALTH ? 1 : 0) + dist/200, dist = |sx-tx|+|sy-ty|,
riflePrep: M24=2, AWM=3, SR25=1. Capped at 9.
Output: `OK PLAN <sniperId> <targetId> <prep>`

### STEP <n>
n 1..100. Advances ticks. Each tick every planned sniper decrements prep; at 0
the shot resolves:
acc = skill*3 + rifleAcc + (STEALTH ? 12 : -8) - dist/40 - armor, where
rifleAcc M24=10, AWM=18, SR25=4. need = 120 + difficulty*8.
Hit when acc >= need.
* HIT: target eliminated, points = value + (STEALTH ? value/4 : 0) + (prep<=2 ? 50 : 0).
  `SHOT <sid> <tid> HIT <points>`
* MISS: `SHOT <sid> <tid> MISS <acc> <need>`, alert += 3 (ASSAULT) or 1 (STEALTH).
Alert changes print `ALERT <value>`. Alert >= 12 -> status FAILED, active targets
escape, plans cleared. All targets down -> CLEARED. tick reaching tickLimit ->
TIMEOUT. Status changes print `STATUS <S>`.
Output: `OK STEP <n> tick <tick>`

### UNDO <n>
n 1..32. Restores the state captured before the n most recent mutating
commands (fewer available -> undo all available).
Output: `OK UNDO <n> tick <tick>`

### QUERY <sub> [args]
* `QUERY SNIPERS` -> `SNIPER <id> <skill> <rifle> <ammo> <kills> <misses> <score> <status>`
* `QUERY TARGETS` -> `TARGET <id> <x> <y> <value> <armor> <state>`
* `QUERY RANK <k>` -> `RANK <pos> <id> <score> <kills>` ordered by score desc,
  kills desc, id asc. Empty -> `RANK EMPTY`.
* `QUERY FIND <minSkill>` -> `FIND <id> <skill> <rifle>` ordered by skill desc,
  id asc. Empty -> `FIND EMPTY`.
* `QUERY STATE` -> two `STATE ...` summary lines.
* `QUERY STATS` -> four `STATS ...` aggregate lines (accuracy in basis points,
  integer mean/median over eliminated target values).

## Error codes
`ERR SYNTAX`, `ERR DOMAIN`, `ERR DUP`, `ERR NOTFOUND`, `ERR NO_AMMO`,
`ERR STATE`, `ERR UNKNOWN`.
