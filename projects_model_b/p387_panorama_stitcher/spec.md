# p387_panorama_stitcher — symbolic panorama planner CLI

Pure `stdin -> stdout` line protocol. Blank lines are ignored. `EXIT`/`QUIT`/EOF
terminate with status 0. Every invalid input prints exactly `ERR <CODE>` and
keeps the process alive with exit code 0.

## Tokens

A line is `COMMAND key=value key=value ...` split on spaces/tabs.
Command names are case-insensitive (canonical output is upper case).
Keys are case-insensitive, 1..16 chars, first letter, rest letters/digits/`_`.
Duplicate key => `ERR ARG`, malformed token => `ERR SYNTAX`.
Identifiers (`id`, `project`) are 1..16 chars of letters/digits/`_`/`-`.

## Frames

Fields (integer only):

| field    | bounds        | default |
|----------|---------------|---------|
| width    | 1..20000      | required|
| height   | 1..20000      | required|
| exposure | 0..10000      | 5000    |
| rotation | -180..180     | 0       |
| overlap  | 0..100        | 20      |
| tint     | -100..100     | 0       |

At most 64 frames are retained. Out-of-bounds values give `ERR RANGE`,
non-integers `ERR SYNTAX`, duplicate ids `ERR EXISTS`, overflow `ERR LIMIT`.

## Commands

- `REGISTER id=<fid> width=<w> height=<h> [exposure= e] [rotation=] [overlap=] [tint=]`
  -> `OK REGISTER id=<fid> frames=<n>`
- `UPDATE id=<fid> [exposure=] [rotation=] [tint=]` (at least one field)
  -> `OK UPDATE id=<fid> exposure=<e> rotation=<r> tint=<t>`
- `REMOVE id=<fid>` -> `OK REMOVE id=<fid> remaining=<n>`
- `STITCH project=<pid> frames=<id,id,...> [mode=linear|wide|crop]`
  -> `OK STITCH project=<pid> band=<BAND> width=<w> height=<h> pixels=<px> quality=<q> grade=<G> frames=<n>`
- `FILTER [field=] [min=] [max=] [sort=] [order=asc|desc] [limit=]`
  -> `OK FILTER field=<f> count=<n> ids=<a,b,...>` (`ids=-` when empty)
- `REPORT scope=frames` -> exposure statistics
- `REPORT scope=projects` -> `count best best_quality mean_quality total_pixels`
- `REPORT project=<pid>` -> stored plan plus leaderboard rank
- `ROLLBACK steps=<n>` -> `OK ROLLBACK steps=<n> depth=<d> frames=<n> projects=<p>`

`ERR UNKNOWN` for an unknown command, `ERR NO_HISTORY` when rollback depth is
insufficient.

## Stitching arithmetic (all non-negative floor division)

```
width  = w[0] + sum_{i>=1} max(1, (w[i] * (100 - overlap[i])) // 100)
height = max(1, (max(height[i]) * factor(mode)) // 100)   # factor: 100/120/85
pixels = width * height
mean_e = sum(exposure[i]) // n
spread = sum(|exposure[i] - mean_e|) // n
twist  = sum(|rotation[i]|) // n
penalty= 2*spread + 3*twist + 5*(100 - min_overlap[i>=1])
quality= clamp(10000 - penalty, 0, 10000)
grade  = PRISTINE >=8000, GOOD >=6000, FAIR >=3000, else POOR
```

`FILTER` accepts `field/sort` in `exposure,width,height,rotation,overlap,tint`.
Ordering is the sort field then `id` ascending as the stable tie-break; `desc`
reverses only the primary key. `limit=0` means unlimited (max 64).

## State

Journal keeps one snapshot per successful mutation (REGISTER/UPDATE/REMOVE/
STITCH) plus the empty base snapshot. `ROLLBACK steps=k` restores the snapshot
`k` mutations earlier, discarding newer snapshots and all newer plans.
