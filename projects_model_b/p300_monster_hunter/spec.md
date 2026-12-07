# Monster Hunter Guild Engine (Model B)

## Protocol
Pure stdin to stdout. One command per non-blank line, tokens separated by
spaces in `key=value` form. `EXIT`, `QUIT` or EOF ends the process with code
0. Malformed input prints one `ERR <CODE>` line and does not terminate.

## Commands
- `REGISTER id=H1 weapon=iron armor=leather rank=1`
  Creates a hunter with 300 coins. Weapon tiers: bone, iron, steel, crystal,
  dragon (1..5). Armor tiers: leather, chain, plate, rune, mythic (1..5).
- `HUNT id=H1 monster=M003 tactic=trap`
  Tactic bonuses: strike=8, trap=14, ambush=20.
  `attack = 25 + weapon*14 + armor*7 + rank*10 + tactic`.
  A hunt wins when `attack >= threat`. Wins add the monster reward to score
  and `reward // 2` coins. Losses add `threat // 10` score and `threat // 20`
  coins. Every hunt increments the hunt count; every third hunt raises rank
  by one up to rank 5.
- `CRAFT id=H1 slot=weapon tier=3`
  Upgrades one slot to a strictly higher tier. Cost is
  `(tier - current_tier) * 150` coins.
- `ROLLBACK id=H1 steps=1`
  Restores the snapshot before the selected prior mutation and discards that
  hunter's later journal entries. Other hunters' history is retained.
- `FILTER zone=forest min_threat=50 sort=threat limit=3`
  Filters the six fixed monsters. Sorts: threat ascending, reward descending,
  id ascending; reward descending, threat ascending, id ascending; or id
  ascending. The header is `FILTER count=N`.
- `LEADERBOARD top=3`
  Hunters sorted by score descending, hunts descending, id ascending.
  Header is `LEADERBOARD count=N`.
- `REPORT` or `REPORT id=H1`
  Integer mean, median, nearest-rank p90 and outliers over hunt score gains.
  An outlier is a gain greater than twice the mean.

## Monsters
M001 forest 40 180; M002 forest 75 340; M003 desert 110 520;
M004 desert 160 760; M005 volcano 210 1050; M006 volcano 270 1400.

## Error codes
BAD_ARG, UNKNOWN_CMD, DUP_ID, NO_HUNTER, NO_MONSTER, TIER, COINS,
NO_HISTORY. All errors exit 0.
