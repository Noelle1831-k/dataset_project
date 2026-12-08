# Pixel Warrior — Model-B CLI Contract

Pure stdin -> stdout line protocol. Blank lines are ignored. `EXIT` and `QUIT` stop
the engine with exit code 0. Every command failure prints `ERR <CODE>` on stdout
and leaves the run state untouched; the process still exits 0 at end of input.

## State

One run holds: `level` (0..5), `weapon` (sword|axe|spear), `score`, `kills`,
`turn`, and per-stat upgrade levels (`atk`, `def`, `spd`). A run also owns a
registry of enemies seeded at INIT: ids `1..6+2*level`, with
`max_hp = 40 + id*7 + level*5` and `def = 2 + (id % 4) + level`.
Each enemy tracks `hp`, `alive`, `damage` (total damage absorbed).

Damage formula: `power + weapon_bonus + atk_level*2 - enemy_def`, floored at 1.
`weapon_bonus`: sword 6, axe 9, spear 4.

## Commands

- `INIT weapon=<w> level=<n>` — reset everything and seed the wave.
  Reply: `INIT level=<n> weapon=<w> enemies=<k> hp_pool=<sum of max_hp>`.
- `ENGAGE id=<e> power=<p>` — strike enemy `e` for `p` (1..999).
  Reply: `HIT id=<e> dmg=<d> hp=<hp> score=<score>`, plus
  `KILL id=<e> bonus=<b> kills=<k> score=<score>` when hp reaches 0.
  Score gains damage always and `50 + max_hp` on a kill.
- `UPGRADE stat=<atk|def|spd>` — pay `40 + current_level*20` score.
  Reply: `UPGRADE stat=<s> level=<new> cost=<c> score=<score>`.
- `ROLLBACK steps=<n>` — restore the snapshot recorded before the n-th
  most recent mutation and discard that snapshot plus newer ones.
  Reply: `ROLLBACK steps=<n> score=<s> kills=<k> turn=<t> alive=<a>`.
- `FILTER [min_hp=<n>] [status=alive|dead|all] [sort=id|hp|name|dmg] [limit=<k>]`
  — default status `all`, sort `id`, limit `64`. Reply `FILTER count=<n>` then
  one `ENEMY id=.. name=.. hp=.. max=.. def=.. alive=0|1 dmg=..` line per hit.
  Sorting: `id` asc; `hp` (hp asc, id asc); `name` (name asc, id asc);
  `dmg` (damage desc, id asc).
- `REPORT` — aggregate alive-enemy hp stats plus a damage leaderboard.
  Reply `REPORT score=.. kills=.. turn=.. alive=.. total=.. weapon=.. level=..`,
  `STATS hp_mean=.. hp_median=.. hp_p90=..`, then up to three
  `TOP rank=<r> id=<e> dmg=<d>` lines.
- `EXIT` / `QUIT` — reply `BYE score=<s> kills=<k>` and stop.

Percentiles are integer-only: mean is floor(total/alive), median is the
lower-middle value for odd counts and the floor mean of the two middles for
even counts, p90 is the element at index `ceil(9*n/10)-1` of the ascending list.
Empty alive sets report zeros.

## Error codes

`ERR NO_RUN`, `ERR BAD_SYNTAX`, `ERR BAD_ARG`, `ERR UNKNOWN_CMD`,
`ERR NOT_FOUND`, `ERR ENEMY_DOWN`, `ERR LOW_SCORE`, `ERR NO_HISTORY`.

Any unknown command word or unknown/duplicate/malformed `key=value` token is a
syntax-class error; known commands with missing, out-of-range or unknown
arguments report `ERR BAD_ARG`.
