# War Command - Model B Specification

War Command is a deterministic stdin/stdout strategy engine. Each input line is
one command; blank lines are ignored. `EOF`, `EXIT`, or `QUIT` ends the session
with exit code 0. Invalid input never terminates the process: it prints one
`ERR <CODE>` line and the session continues.

## Commands

- `INIT supply=<int> capacity=<int>` resets the campaign. Bounds: supply
  0..1000000, capacity 1..1000. History is cleared.
- `DEPLOY id=<id> type=<infantry|cavalry|artillery> power=<int> upkeep=<int>
  sector=<sector>` adds a garrison unit. power 1..9999, upkeep 0..9999.
  Total upkeep may not exceed supply; unit count may not exceed capacity.
- `ORDER id=<id> action=<march|fortify|rally|disband|assault> [sector=<sector>]
  [target=<id>]` mutates one or two units and advances the tick. `march`
  relocates and marks the unit marching; `fortify` marks it fortified; `rally`
  adds 10 power and 2 upkeep when the supply budget permits; `disband` removes
  it; `assault` resolves a deterministic battle against `target`.
- `ROLLBACK steps=<int>` restores the last N pre-mutation snapshots (1..32).
- `FRONT [type=...] [status=...] [sector=...] [min_power=<int>]
  [sort=power|id|upkeep] [order=asc|desc] [limit=<int>]` prints matching units
  followed by a count line.
- `REPORT` prints aggregate and percentile statistics.
- `EXIT` / `QUIT` prints `BYE` and exits 0.

## Battle rule

Attacker score is `power * 10000`. Defender score is `power * 10000 + 500` plus
`2000` when the defender is fortified. A tie favors the defender. The winner
loses `floor(loser_power / 2)` power, with a minimum of 1. The attacker occupies
the defender's sector on a win. The loser is removed.

## Output and errors

Successful mutations use `OK <COMMAND> ...` with canonical lowercase keys.
`FRONT` emits zero or more `UNIT ...` lines then `OK FRONT count=N`. Errors are a
single `ERR CODE`, where CODE is one of `SYNTAX`, `BAD_ARG`, `NO_INIT`,
`UNKNOWN_TYPE`, `DUPLICATE`, `CAPACITY`, `SUPPLY`, `NOT_FOUND`, or `HISTORY`.

## Determinism

All arithmetic is integer arithmetic. Sorting always uses the requested primary
key and then unit id ascending as the stable secondary key. There is no clock,
random source, file access, or network access.
