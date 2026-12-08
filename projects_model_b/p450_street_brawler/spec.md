# Street Brawler (Model B)

Deterministic stdin/stdout combat-arena simulator distilled from a side-scrolling
action game. Every mutation is journaled so a sequence of commands can be rolled
back exactly.

## Protocol

One command per line. Blank lines and lines beginning with `#` are ignored.
Arguments are unordered `key=value` pairs. All numeric work uses integers.

| Command | Form | Effect |
|---|---|---|
| INIT | `INIT [rounds=1..20] [maxhp=10..500] [combo=1..5]` | Reset arena and defaults |
| SPAWN | `SPAWN id=<id> [hp=1..500] atk=1..100` | Create an active fighter |
| STRIKE | `STRIKE attacker=<id> target=<id> power=0..200 combo=1..5` | Basic combo attack |
| GUARD | `GUARD id=<id> mode=hold|dodge|none` | Set one-shot defensive stance |
| SPECIAL | `SPECIAL attacker=<id> target=<id>` | Meter-consuming finisher |
| REPORT | `REPORT [id=<id>] [scope=all|active|ko] [sort=id|score|hp] [limit=1..32]` | Query/leaderboard |
| UNDO | `UNDO steps=1..N` | Restore a previous committed state |
| EXIT / QUIT | no arguments | Clean exit |

## Combat rules

- Basic damage is `power * (100 + combo * 20) / 100`, floor division.
- A `hold` guard halves damage; a `dodge` guard quarters it. The stance is
  consumed by any strike or special.
- A strike grants `10 * combo` meter, capped at 100, and adds damage to the
  attacker's score. A combo is loud when `combo >= combo_threshold`.
- A special needs exactly 100 meter, deals `attack * 3 + 25`, applies the
  target's guard, clears meter, and adds damage plus a 50-point knockout bonus.
- A fighter at zero HP becomes `ko`; no further action may use them.
- Invalid commands print `ERR <CODE>` and do not change state; the exit code
  remains zero. Undo history is truncated at the restored revision.
