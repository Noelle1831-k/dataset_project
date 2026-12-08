# Tactical Warfare — deterministic CLI specification

The engine reads whitespace-separated commands from standard input and writes one
canonical result per non-blank input line. Blank lines are ignored. `EXIT` prints
`BYE` and terminates with status 0; EOF also terminates with status 0. Every error
prints one `ERR <CODE>` line and processing continues. Integers are decimal and
all coordinates use Manhattan distance.

## State

A battle has a width/height grid, at most 64 units, per-side score counters, and a
journal of snapshots taken immediately before each successful mutation. `INIT`
must be the first effective command. Unit status is `active` or `dead`.

## Commands

### INIT width=<1..200> height=<1..200>
Creates a fresh battlefield and clears the journal. A second INIT returns
`ERR STATE`. Success: `OK INIT width=<w> height=<h>`.

### DEPLOY id=<name> side=<blue|red> kind=<infantry|cavalry|artillery> x=<int> y=<int> hp=<1..999> atk=<1..999> range=<1..20>
Adds an active unit. IDs match `[A-Za-z0-9_]{1,20}` and are case-sensitive.
Coordinates must lie inside the grid; an occupied active cell returns
`ERR OCCUPIED`. Duplicate IDs return `ERR DUP`. A full roster returns `ERR FULL`.
Success: `OK DEPLOY id=<id>`.

### MOVE id=<name> x=<int> y=<int>
Moves an active unit. Allowed distance depends on kind: infantry 2, cavalry 4,
artillery 1. A longer move returns `ERR ARG`; leaving the grid returns
`ERR BOUNDS`; another active unit's cell returns `ERR OCCUPIED`. Success:
`OK MOVE id=<id> x=<x> y=<y>`.

### STRIKE id=<name> target=<name>
The attacker must be active, the target active and on the opposing side, and
their Manhattan distance must not exceed the attacker's `range`. Damage is
`max(1, atk - distance)`. The target loses that amount of HP (zero at minimum);
HP is capped at zero. Score for the attacking side gains the actual HP removed,
plus 25 for a destroyed unit. Success:
`OK STRIKE <attacker> <target> dmg=<damage> hp=<remaining> status=<status>`.

### ROLLBACK [steps=<1..100>]
Restores the state from before the earliest of the last N successful
DEPLOY/MOVE/STRIKE commands. Default N is 1. If fewer snapshots exist, print
`ERR EMPTY` and change nothing. Rollback is not itself journaled. Success:
`OK ROLLBACK steps=<n>`. A rollback also discards the replayed journal entries.

### REPORT mode=<units|leaderboard|stats> [filters]
`units` accepts optional `side`, `status`, `kind`, `minhp`, `maxhp`, `sort`
(`id_asc|hp_desc|hp_asc|atk_desc`, default `id_asc`) and `limit` (1..100).
Filters default to `all`; `minhp` defaults 0 and `maxhp` 999. Results are sorted,
with ID ascending as the final tie-break, and rendered as
`UNIT id=<id> side=<side> kind=<kind> x=<x> y=<y> hp=<hp> atk=<atk> range=<range> status=<status>`.
No matches print `EMPTY units`.
`leaderboard` accepts optional `limit` (1..2) and prints both sides in
score-descending, side-ascending order as
`SIDE side=<side> score=<score> kills=<kills> damage=<damage> active=<active>`.
`stats` takes no filters and prints
`STATS total=<n> active=<n> dead=<n> avg_hp=<n> median_hp=<n> p90_hp=<n> outliers=<n> top_side=<side|tie>`.
Average is a non-negative floor. Median uses the lower middle of all unit HP
values. P90 is nearest-rank. An outlier is a unit whose HP is below half of the
integer mean; when the mean is zero there are no outliers.

### EXIT
Prints `BYE` and stops.

## Errors

`SYNTAX` for malformed lines/tokens/unknown keys; `STATE` for commands before
INIT or duplicate INIT; `ARG` for invalid values or tactical limits; `BOUNDS`
for out-of-grid positions; `DUP` for duplicate IDs; `FULL` for roster capacity;
`NOT_FOUND` for unknown units; `OCCUPIED` for a taken cell; `EMPTY` for an
impossible rollback. Failures never mutate state and always exit 0 at session end.
