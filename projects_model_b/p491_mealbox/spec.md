# MealBox CLI

`stdin` line protocol; blank lines ignored; `EXIT`/`QUIT`/EOF stops with status 0.

## Commands
- `REGISTER <uid> <BASIC|PLUS|FAMILY> <zip>` creates a subscriber. Zip is 10000..99999.
- `CATALOG <item> <restaurant> <price_cents> <prep_min> <slots_mask>` adds a menu item (100..10000, 5..120, 1..127).
- `SELECT <uid> <item> <qty>` sets a basket quantity (1..9), enforcing weekly meal capacity (2/4/6) and budget (6000/12000/18000 cents).
- `CANCEL <uid> <item>` removes a selected item.
- `SCHEDULE <uid> <day 0..6> <window 0..3>` records delivery; fee is 499/299/0 cents by plan.
- `LEADERBOARD <k 1..5>` ranks restaurants by units, then revenue, then restaurant id; emits menu price stats.
- `ROLLBACK <uid>` restores the most recent snapshot for that subscriber.

## Outputs
Success lines begin with `OK`; list lines use `|`; failures are a single `ERR <CODE>` and never change state. Integer arithmetic only, no floats.
