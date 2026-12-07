# Board Game Recommendation Assistant

Deterministic stdin -> stdout catalogue engine. Every line is one command; blank
lines are ignored; `QUIT` or EOF ends the process with exit code `0`. All
arithmetic is exact integer arithmetic (no floating point, no rounding).

## State

* `games` — ordered list of at most `200` games.
* `prefs` — active user preference: players (`1..20`, default `4`), duration
  (`5..600` minutes, default `60`), complexity (`1..5`, default `3`), theme
  (default `any`).
* `hist` — undo stack of at most `512` inverse records.
* counters `adds` / `undos` — total successful `ADD` / `UNDO` commands.

A game record is `id name minp maxp dur cx rating theme`:

| field    | meaning                    | range            |
|----------|----------------------------|------------------|
| `id`     | key, `[A-Za-z0-9_-]`       | 1..20 chars      |
| `name`   | printable token            | 1..31 chars      |
| `minp`   | minimum players            | 1..20, `<= maxp` |
| `maxp`   | maximum players            | 1..20, `>= minp` |
| `dur`    | playing time in minutes    | 5..600           |
| `cx`     | complexity                 | 1..5             |
| `rating` | quality rating             | 0..100           |
| `theme`  | theme token                | 1..20 chars      |

## Commands

### `ADD <id> <name> <minp> <maxp> <dur> <cx> <rating> <theme>`
Creates a game. Reply `OK ADD <id>`.
Errors: `ERR BAD_ARGS`, `ERR BAD_ID`, `ERR DUP_ID`, `ERR BAD_RANGE`, `ERR FULL`.

### `PREF <players> <dur> <cx> <theme>`
Replaces the active preference tuple. Reply `OK PREF <p> <d> <c> <theme>`.
Errors: `ERR BAD_ARGS`, `ERR BAD_VALUE`.

### `UPDATE <id> <field> <value>`
Mutates one field of an existing game. `field` is one of
`name minp maxp dur cx rating theme`. Reply `OK UPDATE <id> <field> <value>`.
Errors: `ERR BAD_ARGS`, `ERR NO_GAME`, `ERR BAD_FIELD`, `ERR BAD_VALUE`.

### `DEL <id>`
Removes a game. Reply `OK DEL <id>`.
Errors: `ERR BAD_ARGS`, `ERR NO_GAME`.

### `UNDO`
Reverts the most recent successful state transition (add, delete, update or
preference change). Reply `OK UNDO <add|del|update|pref>`.
Errors: `ERR NO_HISTORY`.

### `REC <limit>`
Ranks eligible games for the active preference. A game is eligible when the
preference player count lies inside `[minp, maxp]`, `|dur - pref_dur| <= 90`
and `|cx - pref_cx| <= 2`. Score (integer, `0..950`):

```
300  when minp <= players <= maxp
200 / 130 / 60  when |dur - pref_dur| <= 15 / 45 / 90  (else 0)
150 / 90 / 30   when |cx  - pref_cx|  == 0 / 1 / 2     (else 0)
100  when theme == pref_theme, or 50 when pref_theme == "any"
2 * rating
```

Output: `REC <count>` then one `<id> <score>` line per game, ordered by score
descending, then `id` ascending. `limit` is `1..100`.
Errors: `ERR BAD_ARGS`, `ERR BAD_LIMIT`.

### `SEARCH <field> <value>`
Filtered discovery. Fields:

* `theme` — exact theme match (token)
* `players <n>` — `minp <= n <= maxp`
* `cxmax <n>` — `cx <= n`
* `durmax <n>` — `dur <= n`
* `ratingmin <n>` — `rating >= n`

Output: `SEARCH <count>` then `<id> <name> <rating> <cx> <dur>` per game ordered
by rating descending then `id` ascending.
Errors: `ERR BAD_ARGS`, `ERR BAD_FIELD`, `ERR BAD_VALUE`.

### `STATS`
`STATS games=<n> adds=<n> undos=<n> themes=<n> avg_rating=<n> avg_cx=<n> avg_dur=<n> top=<theme|->`
with floor integer means and `top` = most frequent theme (ties broken by
ascending theme name, `-` when empty).

### `QUIT`
Terminates silently with exit code `0`.

## Guarantees

* No clock, no RNG, no filesystem, no network, no floating point.
* Every malformed command answers a single `ERR ...` line and never aborts.
* Undo restores the exact prior record, including deleted games.
