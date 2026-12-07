# Pixel Warrior - Deterministic Combat Simulation

Pure stdin/stdout line protocol. Blank lines are ignored. Every command prints
`OK ...` on success or `ERR <CODE>` on failure and always exits with code 0.
`QUIT` and EOF terminate with exit 0.

## Commands
- `INIT <max_waves> <hp>` : reset the arena, wave 1, atk 5, score 0, coins 200.
- `SPAWN <id> <type> <hp> <atk>` : add enemy (type grunt|brute|elite).
- `STRIKE <id> <power>` : damage = power + player atk; kill pays bounty.
- `UPGRADE <weapon> <level>` : weapon blade|axe|bow, level = current + 1 (1..5),
  cost 40 * level coins, each level grants +3 atk.
- `WAVE` : retreat costs the summed attack of living enemies, then wave += 1.
- `UNDO` : restore the state before the last successful mutation.
- `LIST <wave|ALL>` : list enemies sorted by hp desc, then id asc.
- `TOP <k>` : rank enemies by threat = hp * atk desc, then hp desc, id asc.
- `STATE` : player summary.
- `STATS` : aggregated enemy statistics (integer means and medians).
- `QUIT` : print `OK QUIT` and stop.

## Error codes
`NOT_INIT ARG RANGE TYPE ID FULL NOTFOUND WEAPON LEVEL COINS DEAD MAXWAVE EMPTY CMD`

## Parity rules
All arithmetic is exact integer arithmetic. Averages use floor division on
non-negative values. Ties always break on ascending enemy id. Numeric bounds:
max_waves 1..20, hp 1..100000, enemy hp 1..10000, enemy atk 0..1000,
power 1..10000, enemies 200, undo log 1024, integers at most 12 digit digits.
