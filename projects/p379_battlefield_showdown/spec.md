# Battlefield Showdown — deterministic battle simulation engine

Line protocol on stdin, one command per line. Blank lines are ignored, `QUIT`
or EOF terminates with exit code 0. Every failure prints a single `ERR <CODE>`
line and still exits 0. Integers only: no floating point, no clock, no RNG.

## Commands

| Command | Grammar | Success output |
| --- | --- | --- |
| INIT | `INIT <capacity>` | `OK INIT <capacity>` |
| ADD | `ADD <id> <A\|B> <hp> <atk>` | `OK ADD <id> <team> <hp> <atk>` |
| ACT | `ACT <attacker> <target>` | `OK ACT <att> <tgt> <dmg> <hp_left> <kills>` |
| STEP | `STEP <ticks>` | `OK STEP <ticks> <ticks_run> <eliminated>` |
| UNDO | `UNDO <count>` | `OK UNDO <count> <restored>` |
| LIST | `LIST <A\|B>` | `OK LIST <team> <n>` + n rows |
| RANK | `RANK <k>` | `OK RANK <n>` + n rows |
| STATS | `STATS` | `OK STATS ...` + 2 team rows |
| STATE | `STATE` | `OK STATE <n>` + n rows |
| QUIT | `QUIT` | (no output, exit 0) |

## Damage model

`damage = atk + 10` when the attacker already has 3 or more kills, otherwise
`damage = atk`. Damage actually applied is `min(damage, target.hp)`, so the
aggregate damage counter never over-counts. A target reaching 0 hp becomes DEAD
and the attacker gains one kill.

`STEP` runs up to `ticks` rounds. In each round every living unit (ordered by
ascending id) strikes the living enemy with the lowest hp (ties by smallest id).
If a unit has no living enemy the round loop stops immediately.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR NO_STATE`, `ERR CAPACITY`, `ERR DUP_ID`,
`ERR NO_UNIT`, `ERR NO_TARGET`, `ERR SELF_TARGET`, `ERR FRIENDLY_FIRE`,
`ERR DEAD_ATTACKER`, `ERR NO_HISTORY`.

`ADD`, `ACT` and `STEP` each push a full snapshot before mutating; `UNDO k`
restores the k most recent snapshots (clamped to what is available).
