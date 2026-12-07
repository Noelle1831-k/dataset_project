# Wild West Shootout

A deterministic, line-oriented simulation of cowboy-versus-outlaw gunfights.
The engine reads commands from standard input and writes one result line per
non-blank command. `QUIT` and end-of-file both exit with status 0.

## Commands

- `INIT <capacity> <mode>` initializes a fresh town. Capacity is 1..64 and mode
  is `DUEL` or `RAID`. All fighters, counters, and undo history are cleared.
- `ADD <id> <role> <hp> <ammo> <power>` recruits a fighter. IDs are 1..9999,
  roles are `COWBOY`, `OUTLAW`, or `CIVILIAN`, hp is 1..500, ammo is 0..50,
  and power is 0..100.
- `TRAIN <id> <power_delta> <ammo_delta>` changes power and ammo, clamped to
  0..100 and 0..50. Deltas are in -100..100.
- `SHOOT <attacker> <target> <weapon> <distance>` resolves one shot. Weapons
  are `REVOLVER`, `SHOTGUN`, and `RIFLE`; distance is 1..40. A fighter with no
  ammo cannot shoot. Every legal shot consumes ammo. A target reduced to zero
  hp is removed from the roster.
- `UNDO` restores the complete state before the latest successful `ADD`,
  `TRAIN`, or `SHOOT`.
- `RANK <limit> [role]` lists living fighters ordered by score descending,
  power descending, then id ascending. The optional role filters the list.
- `STATS` prints roster counts, shot counters, average hp, and top score.

## Deterministic combat

Weapon specifications are `(ammo_cost, base_damage, accuracy_bonus, min_range,
max_range, optimal_range)`:

- REVOLVER = (1, 16, 30, 1, 12, 6)
- SHOTGUN = (2, 26, 20, 1, 8, 3)
- RIFLE = (1, 20, 42, 4, 20, 10)

For a shot, using the attacker's pre-shot power and ammo:

`attack = power * 4 + ammo * 3 + accuracy_bonus`

`defense = target_power * 2 + distance * 9 + target_hp // 12`

A shot hits when the distance is within the weapon range and
`attack >= defense`. A hit deals:

`damage = max(1, base_damage + attacker_power // 2 + attacker_ammo // 4 - distance // 2 - target_power // 6 + mode_bonus)`

where mode_bonus is 3 in DUEL and 0 in RAID.

## Scoring and errors

A hit on a civilian costs 20 points in DUEL or 30 in RAID. A cowboy gains 25
for an outlaw kill, while an outlaw gains 20 for a cowboy kill. Friendly kills
cost 10 (cowboy on cowboy) or 5 (outlaw on outlaw) points. Invalid operations
print a stable error such as `ERR ARGS`, `ERR NO_INIT`, `ERR DUP_ID`,
`ERR CAPACITY`, `ERR DOMAIN`, `ERR NOT_FOUND`, `ERR ROLE`, `ERR AMMO`,
`ERR TARGET`, `ERR UNDO_EMPTY`, or `ERR UNKNOWN`, always with exit status 0.
