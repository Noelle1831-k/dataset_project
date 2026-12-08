# Superhero Showdown — Model-B CLI Specification

Pure `stdin -> stdout` line protocol. Every command produces exactly one or more
deterministic lines. Blank lines are ignored, `EOF` and `EXIT` terminate with code 0.
Malformed or out-of-domain input prints one `ERR <CODE>` line and the session continues.

## Commands

### ROSTER hid=<id> name=<name> power=<int> agility=<int> energy=<int>
Registers a superhero. `hid`/`name` are 1..24 char `[A-Za-z0-9_-]` tokens.
`power`/`agility` in `1..999`, `energy` in `0..100000` (also the energy ceiling).
Capacity 64 heroes.

`OK ROSTER hid=<hid> energy=<e> heroes=<count>`

### SUMMON vid=<id> hp=<int> armor=<int> threat=<int>
Creates a villain. `hp` in `1..100000`, `armor` in `0..9000` basis points,
`threat` in `1..10`. Capacity 32 villains.

`OK SUMMON vid=<vid> hp=<hp> villains=<count>`

### STRIKE hid=<id> vid=<id> combo=<int>
A combo strike with `combo` in `1..20`. Energy cost `3 + combo*2`; a hero with
insufficient energy is rejected without mutating state. Villains at `0` hp are rejected.

```
raw       = power*100 + agility*combo*7 + combo*combo*3
effective = raw * (10000 - armor) // 10000
crit      = combo >= 5
effective = effective * 3 // 2   (only when crit)
damage    = min(effective, hp)
```

`OK STRIKE hid=<hid> vid=<vid> damage=<d> hp=<hp> crit=<0|1> defeated=<0|1>`

### ROLLBACK n=<int>
Undoes the last `n` successful strikes (`1..64`) in reverse order, restoring hero
energy, hero/villain statistics and villain hp exactly. `ERR NO_HISTORY` when fewer
strikes than requested are recorded; nothing is undone in that case.

`OK ROLLBACK n=<n> remaining=<journal length>`

### LEADERBOARD k=<int> [min=<int>]
Top-K ranking of heroes whose `total_damage >= min` (default 0). Ordering:
`total_damage` desc, then `power` desc, then `hid` ascending (ASCII).

```
OK LEADERBOARD n=<entries>
RANK rank=<1-based> hid=<hid> name=<name> damage=<d> strikes=<s> energy=<e>
```

### REPORT [vid=<id>]
Without `vid`: global integer statistics over recorded strike damages
(`mean = total // strikes`, lower median `sorted[(n-1)//2]`,
`p90 = sorted[(9*(n-1))//10]`, all `0` when no strikes). With `vid`: that villain's state.

```
OK REPORT heroes=<h> villains=<v> strikes=<s> damage=<d> mean=<m> median=<med> p90=<p90> defeated=<dv>
OK REPORT vid=<vid> hp=<hp> armor=<a> threat=<t> strikes=<s> damage=<d> defeated=<0|1>
```

### EXIT / QUIT
Terminates immediately with exit code 0 and no output.

## Error codes
`CMD` unknown command · `SYNTAX` malformed token / unknown key / duplicate key ·
`ARG` missing required key · `TYPE` non-integer · `RANGE` outside bounds ·
`DUP_ID` duplicate id · `FULL` capacity · `NO_HERO` / `NO_VILLAIN` lookup ·
`DEFEATED` villain already down · `LOW_ENERGY` · `NO_HISTORY`.

All numbers are integers; no floating point is used anywhere.
