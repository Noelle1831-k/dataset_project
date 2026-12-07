# Fantasy Creature Creator — CLI contract

Pure stdin -> stdout, one command per line. Blank lines are ignored. `QUIT`
or EOF terminates with exit code 0. Invalid input prints one `ERR <CODE>` line
and never terminates the engine.

## Vocabulary

* slot: `head`, `body`, `wings`, `tail`
* color: `red`, `blue`, `green`, `violet`, `gold`, `silver`
* pattern: `plain`, `striped`, `spotted`, `swirl`
* metric: `power`, `agility`, `charm`, `cost`, `total`
* id: 1..16 chars, `[a-z0-9_]`, first char not `_`
* name: 1..12 chars, `[A-Za-z0-9_]`
* part token: `<name>:<quality>` where quality is an integer in 1..100
* integer tokens are unsigned decimal digits only (no `+`, `-`, space)

## Derived values (exact integer arithmetic)

```
base   = 2*head + 3*body + 2*wings + tail
mult   = plain:100 striped:110 spotted:120 swirl:130
cost   = base * mult / 100          (floor, non-negative)
power  = 2*head + body + wings + color_power
agility= head + 2*wings + tail + color_agility
charm  = body + 2*tail + wings + pattern_charm
total  = power + agility + charm
```

color power/agility: red +5 power, blue +5 agility, green +5 charm,
violet +7 charm, gold +9 power, silver +7 agility.
pattern charm: plain 0, striped 3, spotted 5, swirl 8.

tier: `total >= 400` legendary; `>= 280` epic; `>= 180` rare; else common.

## Commands

### `INIT <capacity> <budget>`
capacity 1..1000, budget 0..100000000. Resets all creatures, history and
counters. `OK INIT <capacity> <budget>`

### `ADD <id> <name> <head:q> <body:q> <wings:q> <head:q> <color> <pattern>`
(parts in slot order head, body, wings, tail). Validation order: argument
count -> id -> name -> each part token left to right -> color -> pattern ->
duplicate id -> capacity -> budget. `OK ADD <id> <cost>`

### `UPDATE <id> <slot> <quality>`
Validation order: argument count -> slot -> quality -> creature exists ->
budget. `OK UPDATE <id> <oldcost> <newcost>`

### `DELETE <id>`
Validation order: argument count -> id format -> creature exists.
`OK DELETE <id> <freedcost>`

### `UNDO <n>`
n 0..1000. Reverts at most n successful mutations, newest first.
`OK UNDO <applied>`

### `LIST <slot> <lo> <hi>`
lo, hi 1..100 with lo <= hi. Emits `LIST <count>` then one line per matching
creature sorted by id ascending: `<id> <quality> <name>`.

### `TOP <k> <metric>`
k 1..1000. Emits `TOP <n>` then `<id> <metric-value> <name>` sorted by value
descending, ties by id ascending; n = min(k, creature count).

### `STATS`
Exactly eight lines:

```
STATS count=<n> cost=<sum> free=<budget-sum>
MEAN cost=<floor(sum/n)> power=<floor(sum power/n)>
MEDIAN cost=<sorted costs index (n-1)/2, lower median>
RANGE power <min> <max>
TIERS common=<c> rare=<r> epic=<e> legendary=<l>
COLORS red=<..> blue=<..> green=<..> violet=<..> gold=<..> silver=<..>
PATTERNS plain=<..> striped=<..> spotted=<..> swirl=<..>
```

With zero creatures MEAN, MEDIAN and RANGE report `0`, `0` and `0 0`.

## Error codes

`ERR ARGS`, `ERR INT`, `ERR RANGE`, `ERR DUP`, `ERR FULL`, `ERR BUDGET`,
`ERR NOENT`, `ERR DOMAIN`, `ERR NOINIT`.

`ERR NOINIT` is checked before argument counts for every command except
`INIT` and `QUIT`.
