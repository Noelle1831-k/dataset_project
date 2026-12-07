# p292_music_beatmaker — Music Beatmaker CLI

A deterministic 64-step symbolic drum machine. The engine starts with an empty
pattern and default transport settings `bpm=120, swing=50, grid=4`. Every command
reads one line from stdin and writes zero or more stdout lines. Blank lines are
ignored; `QUIT` or EOF exits with code 0. Invalid input prints an `ERR <CODE>`
line and processing continues.

## Data

A hit is `(id, sound, step, velocity)`, where the id matches
`[A-Za-z0-9_]{1,20}`, sound matches `[a-z0-9_]{1,16}`, step is `0..63`, and
velocity is `1..127`. At most 128 hits may exist. The undo stack stores the last
128 ADD/SET/DEL transitions.

## Commands

* `CONFIG <bpm> <swing> <grid>` — set transport. Ranges: bpm `40..300`,
  swing `0..100`, grid `1..16`. It does not modify hits or history.
  Output: `OK CONFIG bpm=<bpm> swing=<swing> grid=<grid>`.
* `ADD <id> <sound> <step> <vel>` — add a unique hit.
  Output: `OK ADD <id>` or `ERR DUP`, `ERR CAP`, `ERR ID`, `ERR SOUND`,
  `ERR ARGS`, `ERR RANGE`.
* `SET <id> <field> <value>` — change `sound`, `step`, or `vel`.
  Output: `OK SET <id> <field> <value>`; missing hit is `ERR NOTFOUND`.
* `DEL <id>` — remove a hit. Output: `OK DEL <id>` or `ERR NOTFOUND`.
* `UNDO` — reverse the latest event mutation. Output:
  `OK UNDO ADD <id>`, `OK UNDO SET <id>`, `OK UNDO DEL <id>`, or `ERR EMPTY`.
* `QUERY <sound> <lo> <hi>` — filter by exact sound (`*` means any) and inclusive
  step range. Hits are ordered by step ascending, velocity descending, id
  ascending. Output `Q <count>` followed by `H <id> <sound> <step> <vel>`.
* `RANK <k>` — top `k` hits (`1..100`) by groove score descending, then
  velocity descending, step ascending, id ascending. Output `K <count>` then
  `R <rank> <id> <score>`, with ranks starting at 1.
* `STATS` — aggregate report:
  `S hits=<n> sounds=<s> steps=<d> total_vel=<sum> mean_vel=<mean> median_vel=<median> min_step=<min> max_step=<max> density_bp=<density>`.
  Empty-pattern min/max steps are `-1`; means and medians are integer floors.

## Score

Let `q = min(63, ((step + grid/2) / grid) * grid)` with non-negative integer
division. Then
`score = vel * 100 + (63 - q) * 5 + (20 if step % grid == 0 else 0) + (swing/10 if step is odd else 0)`.

All arithmetic is exact integer arithmetic. Unknown commands return `ERR CMD`.
