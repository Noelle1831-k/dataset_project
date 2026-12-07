# Conquest Chronicles — CLI Engine Specification

All arithmetic is exact integer arithmetic. Input is one command per line on stdin;
blank lines are ignored. `EXIT` or `QUIT` (case-insensitive) stops with exit code 0.
Malformed commands print `ERR <CODE>` and never terminate the process.

## Domain

A province has: numeric id (1..99999), terrain (`plains|forest|hills|coast`), owner
(0 neutral, 1 player, 2 rival), garrison (0..1000000), resource (0..1000000), and
tech (0..5000). Terrain defence multipliers are plains=1000, forest=1200,
hills=1400, coast=1100 (basis points).

## Commands

- `REGISTER <id> <terrain> <garrison> <resource> <tech> <owner>` creates a province.
  Output `OK REGISTER <id>`. Duplicate id is `ERR EXISTS`.
- `MUSTER <id> <troops>` recruits at the player-owned province. Cost is exactly
  `3 * troops`, troops are 1..200000. Output `OK MUSTER <id> <garrison>`.
- `MARCH <src> <dst> <troops>` sends troops from a friendly province to a
  non-friendly province. Attack power is `troops * (10000 + src_tech) / 10000`
  (floor). Defence is `dst_garrison * terrain_multiplier / 1000` (floor). The
  committed troops leave the source. If attack > defence, the destination is
  conquered with `garrison = max(1, (attack - defence) / 2)` (floor) and the
  output is `OK CONQUER <dst> <garrison>`. Otherwise defence holds, defender
  losses are `min(garrison, (attack * 1000 / multiplier) / 2)` and the output is
  `OK REPEL <dst> <garrison>`.
- `FILTER [key=value ...]` supports `owner`, `terrain`, `min_garrison`,
  `max_garrison`, `min_resource`, `max_resource`, `min_tech`, `max_tech`.
  Output `COUNT <n>` followed by id-sorted `PROV <id> <terrain> <owner>
  <garrison> <resource> <tech>` rows.
- `REPORT [top_k]` prints `TOTAL`, `SUM`, `MEAN`, `MEDIAN`, `P90`, `OWNERS`
  count, owner rollups, and `TOP <rank> <id> <score>` rows. Median is the lower
  middle element; P90 index is `((n-1)*9)/10`. Score is
  `garrison*3 + resource*2 + tech*5`; ranks sort score descending, then garrison
  descending, then id ascending. Default top_k is 3, valid range 1..10.
- `ROLLBACK <n>` restores the state before the last n successful mutations.
  Output `OK ROLLBACK <n> <history_depth_after>`.

## Error codes

`SYNTAX` malformed unknown command / arity / integer token; `ARG` unknown
terrain or filter key; `RANGE` numeric bound or rollback depth; `EXISTS`
duplicate province; `NOT_FOUND` missing province; `STATE` invalid ownership or
same source/destination; `RESOURCE` insufficient muster resources.
