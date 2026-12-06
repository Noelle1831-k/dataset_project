# Sports Skills Tracker — line protocol spec

Reads stdin line by line. Tokens are separated by spaces/tabs. Blank lines are ignored.
`QUIT` or EOF ends the run with exit code 0. Every error is printed to stdout as
`ERR <CODE>` and processing continues with the next line.

## Entity
A tracked skill record has: id, name, category, difficulty (1..10), target points
(1..1000000), total_reps, total_points, best (single-session points), log_count,
status (`active`|`paused`|`done`). Progress percent is
`min(100, floor(total_points * 100 / target))`, evaluated with integers only.

## Commands

| input | success output | errors |
|---|---|---|
| `ADD id name category difficulty target` | `OK ADD <id>` | ARGS, RANGE, DUP_ID, FULL |
| `LOG id reps points` | `OK LOG <id> <progress>` | ARGS, RANGE, NO_ID |
| `SET id field value` | `OK SET <id> <field> <value>` | ARGS, NO_ID, FIELD, RANGE, STATUS |
| `DEL id` | `OK DEL <id>` | ARGS, NO_ID |
| `UNDO` | `OK UNDO <remaining_count>` | ARGS, EMPTY |
| `TOP k [category]` | `R <rank> <id> <points> <best> <progress>` per row, then `END TOP <n>` | ARGS, RANGE |
| `LIST [category]` | `L <id> <category> <difficulty> <progress> <status>` per row, then `END LIST <n>` | ARGS |
| `SEARCH term` | `S <id> <name> <category>` per row, then `END SEARCH <n>` | ARGS |
| `STATS` | `STATS n=<n> active=<a> points=<p> reps=<r> avg=<m> median=<d> top=<id|->` | ARGS |

Unknown verb -> `ERR CMD`.

## Validation order and rules
- Token counts are checked first (`ERR ARGS`). Integer text must be an optional `-`
  followed by digits, magnitude below 1e12, else `ERR ARGS`.
- id: 1..31 chars of `A-Z a-z 0-9 _`. name: 1..63 chars. category: 1..31 chars.
  Any other token shape is `ERR ARGS`.
- ADD: count=6, identifiers, numeric parse, difficulty 1..10 then target 1..1000000
  (`ERR RANGE`), duplicate id (`ERR DUP_ID`), capacity 1024 (`ERR FULL`).
- LOG: count=4, parse reps/points, reps 1..1000 and points 0..1000 (`ERR RANGE`),
  then lookup (`ERR NO_ID`). Success adds both totals, records a new best when
  points > best, increments log_count.
- SET: count=4, lookup first, field in {difficulty,target} (numeric) or `status`
  (token). Bad field -> `ERR FIELD`. Out-of-range numeric or unknown status token ->
  `ERR RANGE` / `ERR STATUS`. Echoes the raw value token.
- DEL: count=2, identifier shape, lookup.
- UNDO: count=1. Restores the state before the most recent successful ADD/LOG/SET/DEL,
  including removal of an ADD that did not exist before. Histories hold 1024 entries.
- TOP: count 2..3, k 1..100, optional category filter. Ordering: total_points desc,
  best desc, total_reps desc, id asc. Rank starts at 1.
- LIST / SEARCH rows are ordered by id ascending (byte-wise). Category filters match
  exactly. SEARCH is a case-sensitive substring test over name and category.
- STATS: avg is the floor of points/n (0 when empty); median is the lower middle of the
  ascending total_points list (0 when empty); top is the rank-1 id or `-`.

All arithmetic is non-negative integer arithmetic, so every language produces
byte-identical output.
