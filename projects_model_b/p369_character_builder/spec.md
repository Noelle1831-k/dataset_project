# Character Builder CLI Specification

All commands are read from stdin, one per line. Blank lines and lines beginning
with `#` are ignored. `EXIT` and `QUIT` terminate with status 0. Output is line
oriented; invalid input emits one `ERR <CODE> ...` line and keeps running.

## Arguments

Arguments are whitespace-separated `key=value` tokens. Keys are lower-case.
Duplicate keys or a token without exactly one `=` produce `ERR SYNTAX`.
Domain validation produces `ERR BAD_ARG`, duplicates `ERR EXISTS`, unknown ids
`ERR NOT_FOUND`, impossible resource use `ERR POLICY`, and empty history
rollback `ERR EMPTY`.

## Commands

- `CREATE id=... name=... race=... class=...`: race is HUMAN, ELF, DWARF or
  ORC; class is WARRIOR, MAGE, ROGUE or CLERIC. Starts at level 1, xp 0, 3
  unspent points. Output: `OK CREATE id=... level=1 xp=0 points=3 score=...`
- `TRAIN id=... xp=N`: adds experience from 1 to 5000, leveling while xp is at
  least `100 * level`. Each level grants 2 points. Maximum level is 20.
- `TRAIN id=... stat=STR|AGI|INT|VIT points=N`: spends 1..unspent points, one
  stat point per point.
- `EQUIP id=... slot=WEAPON|ARMOR|TRINKET item=NAME|NONE`: replaces the item in
  that slot. Item stats: SWORD weapon +4 STR, BOW weapon +3 AGI, STAFF weapon
  +5 INT, SHIELD armor +3 VIT, ROBE armor +2 INT, CHARM trinket +2 AGI, AMULET
  trinket +1 VIT.
- `REMOVE id=...`: deletes a character.
- `ROLLBACK n=N`: restores registry state from N successful mutations ago. N is
  1..number of recorded snapshots. A rollback is not itself recorded.
- `REPORT [race=R] [class=C] [min_level=N] [max_level=N] [sort=score|name|level|xp|points] [order=asc|desc] [top=N]`:
  filters, stable sorts (ties by ascending id), then prints statistics and
  ranked ids. Default sort is score, order desc. `count` is displayed rows.
- `INSPECT id=...`: one `CHAR` line containing identity, effective stats,
  equipment and score.

Score is exact integer: `level*100 + STR*8 + AGI*6 + INT*7 + VIT*5 + xp/10`.
Mean, median and p90 are integer floor statistics over filtered scores.
