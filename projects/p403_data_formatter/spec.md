# Data Formatter CLI

A line-oriented, deterministic data formatting engine. Each input line is one
command; blank lines are ignored. `QUIT` or end of input exits with status 0.

## Records

A record has `id` (1..1000000), `name` (1..20 ASCII word chars), `score`
(0..1000), `city` (1..20 ASCII word chars), and `active` (0 or 1). Names and
cities are case-sensitive; `FORMAT UPPER` changes ASCII letters only.

## Commands

- `ADD id name score city active` adds a record. Duplicate id: `ERR DUP`.
- `UPDATE id name score city active` replaces fields; missing id: `ERR NOTFOUND`.
- `DELETE id` removes a record; missing id: `ERR NOTFOUND`.
- `FORMAT DEDUP name|city` keeps the lowest id of each key and reports removals.
- `FORMAT SCALE score pct` computes `(score*pct)/100`, clamped to 1000.
- `FORMAT UPPER name|city` uppercases ASCII letters.
- `QUERY ALL` lists all records by ascending id.
- `QUERY field op value` filters records; fields `id`, `name`, `score`, `city`,
  `active`; ops `EQ`, `NE`, `LT`, `LE`, `GT`, `GE`. String fields allow only
  `EQ` and `NE`.
- `TOP score|name k` ranks the first `k` records. By score: score descending,
  name ascending, id ascending. By name: name ascending, score descending,
  id ascending.
- `STATS` prints deterministic aggregate statistics.
- `UNDO` restores the state before the most recent successful mutation.

Successful mutations print `OK ...`; query and ranking output is followed by a
`COUNT` line. Invalid commands print `ERR ARGS`, `ERR VALUE`, `ERR DUP`,
`ERR NOTFOUND`, `ERR EMPTY`, or `ERR CMD` and processing continues.
