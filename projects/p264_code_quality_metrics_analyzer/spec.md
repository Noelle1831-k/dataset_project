# Code Quality Metrics Analyzer — CLI Specification

Deterministic stdin -> stdout line protocol. Blank lines are ignored, `QUIT` or EOF
terminates with exit code `0`. Every malformed request prints exactly one `ERR <CODE>`
line and the engine keeps running (exit code stays `0`). Tokens are separated by
arbitrary runs of spaces/tabs.

## Entity

A module record is `ADD <id> <name> <loc> <cx> <dup> <cov> <style>`:

| field | meaning | valid range |
|-------|---------|-------------|
| `id` | unique module key, 1..16 chars of `[A-Za-z0-9_-]` | required |
| `name` | display label, 1..24 chars of `[A-Za-z0-9_-]` | required |
| `loc` | lines of code | 1..100000 |
| `cx` | cyclomatic complexity | 1..1000 |
| `dup` | duplicated-line ratio in basis points | 0..10000 |
| `cov` | test coverage in basis points | 0..10000 |
| `style` | style violations | 0..1000 |

At most `256` modules may be live. `ADD` of a duplicate id -> `ERR ID_EXISTS`,
a 257th module -> `ERR CAPACITY`.

## Composite score (exact integer arithmetic, 0..10000)

```
cx_pts    = 10000 - min(10000, cx * 100)
dup_pts   = 10000 - min(10000, dup)
cov_pts   = cov
style_pts = 10000 - min(10000, style * 250)
score     = (cx_pts + dup_pts + cov_pts + style_pts) // 4
```

Grade: `A` >= 8500, `B` >= 7000, `C` >= 5500, `D` >= 4000, otherwise `F`.

Flags (uppercase, comma separated in this exact lexical order, `NONE` when empty):
`COMPLEXITY_HIGH` when `cx > 20`, `DUP_HIGH` when `dup > 3000`,
`COVERAGE_LOW` when `cov < 6000`, `STYLE_DEBT` when `style > 12`.

## Commands

* `ADD <id> <name> <loc> <cx> <dup> <cov> <style>` -> `OK ADD <id> score=<n>`
* `UPDATE <id> <field> <value>` -> `OK UPDATE <id> <field>=<v> score=<n>`
  * field aliases: `loc|lines`, `cx|complexity`, `dup|duplication`, `cov|coverage`,
    `style|violations`. Value range is validated with the table above.
  * `loc` may not be raised? — no, all in-range updates are allowed.
* `DEL <id>` -> `OK DEL <id>`
* `UNDO` -> `OK UNDO <action> <id>` and reverts exactly the most recent successful
  `ADD`, `UPDATE` or `DEL`. An empty stack -> `ERR NO_UNDO`.
* `SHOW <id>` -> `MOD <id> <name> loc=<n> cx=<n> dup=<n> cov=<n> style=<n> score=<n> grade=<G> flags=<f>`
* `LIST <min_score> [limit]` -> `LIST <count>` then one `MOD` line per match with
  `score >= min_score`, ordered by score descending, then `cx` ascending, then id
  ascending. `limit` defaults to 256, valid `1..256`.
* `RANK <k>` -> `RANK <count>` then `#<pos> <id> score=<n> grade=<G>` for the top
  `k` (valid `1..256`) modules using the same ordering as `LIST`.
* `STATS <field>` -> `STATS <field> count=<n> sum=<n> mean=<n> median=<n> min=<n> max=<n>`
  * field is one of `loc,cx,dup,cov,style,score`; empty store -> all numeric fields `0`.
  * `mean` and `median` are floor integer values; median of an even sample is the
    floor average of the two middle values.
* `SCAN <field> <lo> <hi>` -> `SCAN <count>` then `MOD` lines with `lo <= value <= hi`
  in ascending id order. Requires `0 <= lo <= hi <= 10000`.
* `RECOMMEND <id>` -> `RECOMMEND <id> <count>` then `- <ACTION> gain=<n>` lines,
  descending gain then action name. Gains are recomputed composite improvements:
  * `SPLIT_MODULE` — halve `cx`, gain from the new `cx_pts`.
  * `DEDUPE` — cut `dup` by a quarter (`dup - dup // 4`).
  * `ADD_TESTS` — raise `cov` by 1000 capped at 10000.
  * `FIX_STYLE` — drive `style` to `0`.
  Only actions with `gain > 0` are listed; a clean module prints `- MAINTAIN gain=0`.
* `REPORT` -> `REPORT count=<n> mean_score=<n> gradeA=<n> ... gradeF=<n> worst=<id> best=<id>`
  * best/worst use the `LIST` ordering (best first); empty store uses `NONE`.

## Error codes

`ERR SYNTAX` (unknown command, wrong arity), `ERR BAD_ARG` (non-integer, out of range,
`lo > hi`, bad field), `ERR ID_EXISTS`, `ERR CAPACITY`, `ERR NO_ENTITY` (unknown id),
`ERR NO_UNDO`.
