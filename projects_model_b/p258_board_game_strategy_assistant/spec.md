# Board Game Strategy Assistant (Model B)

A deterministic, stdin-to-stdout strategy engine for a two-faction board
scenario. Every integer is exact; all division is floor division of
non-negative values. Errors print `ERR <CODE>` and always exit `0`.

## Protocol

One command per line as `COMMAND key=value ...`. Blank lines are ignored.
`EXIT` and `QUIT` end the stream. Keys and faction values are
case-sensitive only for command names (commands are accepted uppercase).

## State

The board is the integer square `x,y` in `0..100`. A unit has an id
(`[A-Za-z][A-Za-z0-9_]{0,15}`), faction `A|B`, power `1..1000`, supply
`0..1000`, and status `ACTIVE|ROUTED`. A game is initialized with a
theater name and an objective target.

## Commands

### `INIT name=<token> target=<1..10000>`
Resets all units and history. Output:
`OK INIT name=front target=120 units=0`

### `DEPLOY id=<id> faction=<A|B> x=<0..100> y=<0..100> power=<1..1000> supply=<0..1000>`
Creates an active unit. Duplicate ids are rejected. Before mutating, a
snapshot is recorded. Output:
`OK DEPLOY id=u1 faction=A x=10 y=20 power=100 supply=50`

### `MOVE id=<id> dx=<-50..50> dy=<-50..50> cost=<0..1000>`
Moves an active unit, spends supply, and keeps coordinates on the board.
When remaining supply is at most `10`, a second line is emitted:
`ALERT type=LOW_SUPPLY id=u1 supply=10`.

### `ENGAGE attacker=<id> defender=<id>`
Requires two distinct active units. With Manhattan distance `d`, damage is
`max(1, attacker_power * 100 // (100 + d) + attacker_supply // 25)`.
The attacker spends `min(supply, 10 + power // 20)` supply. Defender
power floors at zero and becomes `ROUTED`; that emits:
`ALERT type=ROUTED id=u2`.

### `ROLLBACK steps=<1..100>`
Restores the state captured before the selected prior mutation and removes
those snapshots. Output:
`OK ROLLBACK steps=2 units=2`

### `FILTER faction=<A|B> [min_power=<0..1000>] [status=<ANY|ACTIVE|ROUTED>] [sort=<power|supply|x|y|id>] [limit=<1..50>]`
Defaults: `min_power=0`, `status=ACTIVE`, `sort=power`, `limit=5`.
Power sorts descending; coordinate and id sorts ascending. Ties use
supply, coordinates, then id. Output starts with
`RESULT count=3 shown=2`, followed by canonical `UNIT ...` lines.

### `REPORT [faction=<A|B|ANY>] [focus=<id>]`
Prints rollups (`units`, `active`, `routed`, `total_power`, `mean_power`,
`median_power`, `p90_power`, and `control`, the active units in the eastern
half), then up to three `RANK` lines. A focus unit adds one `ADVICE` line:
recover, resupply, engage the nearest active enemy, or advance toward center.

## Error codes

`SYNTAX`, `BAD_ARG`, `BOUNDS`, `NOT_INITIALIZED`, `DUPLICATE_ID`,
`NOT_FOUND`, `UNIT_ROUTED`, `INSUFFICIENT_SUPPLY`,
`NOT_ENOUGH_HISTORY`, `UNKNOWN_COMMAND`, `INTERNAL`.
