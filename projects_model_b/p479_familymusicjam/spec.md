# FamilyMusicJam — headless jam-track engine (Model-B cohort)

Line protocol on stdin -> stdout. One command per line, tokens separated by
whitespace, arguments shaped `key=value`. Blank lines are ignored. `EXIT` or
`QUIT` terminates with status 0; EOF also terminates with status 0.

## Token model

* The first token is the command name; it is case-insensitive and stored upper-case.
* Every following token must contain `=`. Key and value must be non-empty.
* Keys are case-insensitive; instrument and `sort` values are lower-cased.
* A repeated key, a token without `=`, an unknown key, or extra arguments on a
  no-argument command yields `ERR SYNTAX`.
* Missing required key, non-numeric number, or number outside its range yields
  `ERR BAD_ARG`.
* Unknown command yields `ERR UNKNOWN_CMD`.

## Entities

A track is `id`, `member`, `instrument`, `tempo` (bpm), `bars`, `level` (skill 1..5).
`id` and `member` are 1..16 chars of `[A-Za-z0-9_-]`.

| constant | value |
| --- | --- |
| tempo range | 40..240 |
| bars range | 1..64 |
| level range | 1..5 |
| instruments | piano, drums, guitar, bass, flute |

Instrument bonus: piano 40, drums 25, guitar 30, bass 20, flute 35.

Score (all integer arithmetic, deterministic):

```
fit   = max(0, 120 - abs(tempo - 90))
score = level * 200 + bars * 3 + fit + bonus[instrument]
```

## Commands

`REGISTER id=<s> member=<s> instrument=<i> tempo=<n> bars=<n> level=<n>`
-> `OK REGISTER <id> score=<s>`; duplicate id -> `ERR DUPLICATE`.

`UPDATE id=<s> field=<tempo|bars|level> value=<n>`
-> `OK UPDATE <id> score=<s>`; unknown id -> `ERR NOT_FOUND`.

`REMOVE id=<s>` -> `OK REMOVE <id>`; unknown id -> `ERR NOT_FOUND`.

`ROLLBACK n=<k>` with `k >= 1`, `k <= journal depth`
-> `OK ROLLBACK n=<k> depth=<d>`; otherwise `ERR NO_HISTORY`.
Each successful mutation first pushes a full state snapshot, so `ROLLBACK n=2`
reverts the last two mutations (including removals).

`FILTER instrument=<i> [minlevel=<n>] [maxtempo=<n>] [sort=<score|tempo|bars|id>]`

```
FILTER count=<c>
ROW id=<id> instrument=<i> tempo=<t> bars=<b> level=<l> score=<s>
...
```

`sort=score` (default) -> score desc, level desc, tempo asc, id asc;
`sort=tempo` -> tempo asc, id asc; `sort=bars` -> bars desc, id asc;
`sort=id` -> id asc.

`LEADERBOARD k=<n>` with `k >= 1` -> `LEADERBOARD count=<c>` then
`RANK <r> <id> score=<s>` for `c = min(k, size)`, ranked by score desc,
level desc, tempo asc, id asc. Empty registry -> `ERR EMPTY`.

`REPORT` (no arguments)

```
REPORT count=<c> mean=<m> median_bars=<mb> p90_tempo=<p> outliers=<o> harmony=<h> instruments=<k> journal=<d> revisions=<r>
```

* `mean` = sum(score) // count (floor)
* `median_bars` = lower median of bars: sorted ascending, index `(count-1)//2`
* `p90_tempo` = nearest-rank percentile: sorted tempo ascending, index
  `ceil(0.9*count)-1` computed as `(9*count+9)//10 - 1`
* `outliers` = tracks with `score * 2 < mean` or `score > mean * 2`
* `harmony` = basis points (`0..10000`) of tracks with 60 <= tempo <= 120:
  `(in_range * 10000) // count`
* `instruments` = number of distinct instruments currently present
* `journal` = current snapshot depth (rewindable mutations)
* `revisions` = total mutations applied since start-up, never decremented

Empty registry -> `ERR EMPTY`.

`INSPECT id=<s>` ->
`TRACK id=<id> member=<m> instrument=<i> tempo=<t> bars=<b> level=<l> score=<s>`
; unknown id -> `ERR NOT_FOUND`.

`EXIT` / `QUIT` -> no output, exit 0.

Errors always print one `ERR <CODE>` line and keep exit status 0.
