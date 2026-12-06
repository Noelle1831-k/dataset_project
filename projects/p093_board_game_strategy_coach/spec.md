# Board Game Strategy Coach — CLI Specification

Deterministic, turn-based coaching engine. Input is a line protocol on stdin,
output is plain text on stdout. Blank lines are ignored. `QUIT` or EOF exits 0.

Every failure prints exactly one `ERR <CODE>` line and continues with exit code 0.

## State

A game holds `n` players (`P1` .. `Pn`). Each player has four integer resources
with the initial values `coins=10, wood=2, stone=2, vp=0`.

Score formula (exact integer arithmetic):

```
score = vp * 100 + coins * 2 + wood * 5 + stone * 6
```

## Commands

### INIT <n>
`1 <= n <= 8`. Creates the players in id order. `OK INIT <n>`.
Errors: `ERR ARGS` (arity/type), `ERR RANGE` (n out of range),
`ERR STATE` (game already initialized).

### SET <pid> <field> <value>
`field` is one of `coins wood stone vp`, `value` is `0..1000`.
Sets the raw amount and records an undo entry. `OK SET <pid> <field> <value>`.
Errors: `ERR NO_INIT`, `ERR ARGS`, `ERR NO_PLAYER`, `ERR BAD_FIELD`, `ERR RANGE`.

### MOVE <pid> <action> <amount>
`action` is one of `BUILD TRADE RECRUIT EXPAND`, `amount` is `1..20`.
Per-unit cost and gain (all applied at once, never partially):

| action  | cost per unit        | gain per unit |
|---------|----------------------|---------------|
| BUILD   | wood 1, stone 1      | vp +2         |
| TRADE   | coins 2              | wood +1, stone +1 |
| RECRUIT | coins 3              | vp +1         |
| EXPAND  | coins 4, wood 1      | vp +5         |

Success prints `OK MOVE <pid> <action> <amount> <vp> <coins> <wood> <stone>`
with the post-mutation values. Errors: `ERR NO_INIT`, `ERR ARGS`,
`ERR NO_PLAYER`, `ERR BAD_ACTION`, `ERR RANGE`, `ERR INSUFFICIENT`.

### UNDO <k>
`k` is `1..100`; rolls back up to `k` recorded mutations (a SET or a MOVE).
`OK UNDO <done>` where `done` is how many entries were actually replayed.
Errors: `ERR NO_INIT`, `ERR ARGS`, `ERR RANGE`, `ERR NO_HISTORY` (empty stack).

### EVAL <pid>
Prints one line: `EVAL <pid> <score> <action> <amount> <delta>`.
For each action take the largest affordable amount capped at 5 (0 when unaffordable)
and compute the score delta it would produce:

```
BUILD    200*a
TRADE      7*a
RECRUIT   94*a
EXPAND   487*a
```

Pick the maximum delta; ties resolve by action name ascending
(`BUILD` < `EXPAND` < `RECRUIT` < `TRADE`). Errors: `ERR NO_INIT`,
`ERR ARGS`, `ERR NO_PLAYER`.

### STATE
Prints `STATE <count>` then one `RANK <pos> <pid> <score>` line per player,
sorted by score descending, then vp descending, then pid ascending.
Errors: `ERR NO_INIT`.

### QUERY <field> <op> <value>
`field` may additionally be `score`, `op` is one of `< <= > >= == !=`,
`value` is `0..10000`. Prints `QUERY <count>` then `Q <pid> <fieldvalue>`
ordered by pid ascending. Errors: `ERR NO_INIT`, `ERR ARGS`, `ERR BAD_FIELD`,
`ERR BAD_OP`, `ERR RANGE`.

### STATS
Prints:
```
STATS <count> <total> <mean> <median> <max> <min>
ACT BUILD <n>
ACT TRADE <n>
ACT RECRUIT <n>
ACT EXPAND <n>
OPS <moves> <undos> <sets>
```
`mean` is `total // count`, `median` is the middle element or the floor
average of the two middle elements of the ascending score list.
Errors: `ERR NO_INIT`.

## Errors

Unknown verb -> `ERR UNKNOWN_CMD`. Wrong argument count -> `ERR ARGS`.
Any command other than `INIT`/`QUIT` before `INIT` -> `ERR NO_INIT`.
