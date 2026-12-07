# ShapeMaster — Symbolic Shape Engine (CLI spec)

Pure stdin -> stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
All geometry is exact integer arithmetic; no floating point is used anywhere.

## State

Each shape: `id`, `type` (`rect|circle|tri|poly`), `x`, `y`, `w`, `h`, `color` (0..15),
`group` (0 = ungrouped, else >= 1) and an insertion sequence number.

Area (integer):
- rect: `w * h`
- tri: `(w * h) // 2`
- poly: `(w * h * 3) // 4`
- circle: `3 * r * r` where `r = (w + 1) // 2`

## Commands

1. `ADD <id> <type> <x> <y> <w> <h> <color>` — create a shape.
   id in 1..1000000 and unique; x,y in -100000..100000; w,h in 1..10000; color 0..15.
   Reply `OK ADD <id>`.
2. `MOVE <id> <dx> <dy>` — translate; resulting x,y must stay in -100000..100000.
   Reply `OK MOVE <id> <x> <y>`.
3. `STYLE <id> <color>` — recolor 0..15. Reply `OK STYLE <id> <color>`.
4. `GROUP <gid> <id> [<id> ...]` — atomically assign all listed shapes to group gid (>=1).
   Reply `OK GROUP <gid> <count>`.
5. `ALIGN <x|y> <value> <id> [<id> ...]` — atomically set the given coordinate of all
   listed shapes. Reply `OK ALIGN <axis> <value> <count>`.
6. `DEL <id>` — remove a shape (recoverable via UNDO). Reply `OK DEL <id>`.
7. `LIST [<gid>]` — print `LIST <n>` then one row per shape sorted by insertion sequence:
   `<id> <type> <x> <y> <w> <h> <color> <group> <area>`.
8. `RANK <k> [<gid>]` — print `RANK <n>` then top-k rows sorted by area DESC, then id ASC:
   `<rank> <id> <area>`. k in 1..1000.
9. `STATS [<gid>]` — print `STATS <gid|0> <count> <sum> <mean> <min> <max> <bx0> <by0> <bx1> <by1>`
   where mean = sum // count (0 when empty) and the bbox spans x..x+w, y..y+h.
10. `UNDO` — restore the state before the most recent successful mutation.
   Reply `OK UNDO <depth>` (depth after popping). Empty history -> `ERR NO_UNDO`.

## Errors

Every failure prints `ERR <CODE>` and leaves the state untouched. Exit status stays 0.
Codes: `SYNTAX`, `CMD`, `TYPE`, `RANGE`, `DUP_ID`, `NO_ID`, `NO_UNDO`, `ARG`.
Numeric parse failures are `SYNTAX`; out-of-domain values are `RANGE`; a bad axis keyword is `ARG`.

## History

Successful ADD/DEL/MOVE/STYLE/GROUP/ALIGN push one snapshot (capacity 32, oldest dropped).
UNDO consumes one snapshot. LIST/RANK/STATS never push.
