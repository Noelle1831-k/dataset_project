# Drift Rivals — CLI Simulation Spec

Pure stdin -> stdout line protocol. Blank lines ignored. EOF or QUIT exits 0.

## State
- Cars: id (int), name (string), grip (1..100), power (1..100), damage (0..100), best (long)
- Track segments: created per car from seed `base` (int) and length `n`
- Combo multiplier: integer basis points (10000 = x1.0), +250 per linked drift, capped 30000

## Commands
- `INIT <base> <segments>` — reset world. base>=1, segments 1..64
- `ADD_CAR <id> <name> <grip> <power>` — grip/power 1..100, id>0 unique
- `RUN <id> <speed> <entry> <drift>` — simulate `segments` corners. speed 1..300, entry 0..100, drift 0..100.
  - per segment i: curve = (base * 31 + i * 17) % 100 ; flow = curve if curve < entry else -curve
  - control = grip*3 + power + entry/4 - drift/3 - damage/2
  - linked = drift >= 40 && curve >= 20
  - mult = min(30000, 10000 + 250 * i) if linked else 10000
  - seg = (speed*control*mult) / 10000 ; seg adjusts by flow when flow<0 -> seg = seg - seg*|flow|/200
  - damage += drift/10 + max(0, curve-entry)/8 ; clamp 0..100
  - total += seg; combo bump when linked
- `UPGRADE <id> <grip_delta> <power_delta>` — apply, clamp 1..100 each. delta -10..10
- `UNDO <k>` — rollback last k state-changing commands (k>=1)
- `QUERY <id>` — one-line car summary; `QUERY rank <limit>` top by best
- `RANK <limit>` — deterministic sort best desc, damage asc, id asc
- `STATS` — aggregate: cars, runs, total_score(sum best), mean (integer), median, max, damaged count
- `STATE` — world header + per-car lines

## Errors
All invalid input prints `ERR <CODE>` to stdout, exit 0, RUN/UPGRADE unaffected.
Codes: BAD_SYNTAX, BAD_ARG, DUP_ID, NO_CAR, NO_INIT, BAD_STATE, LIMIT, RANGE.
