# Art Element Organizer (Model B)

A line-oriented, deterministic art-asset organizer. Every command is read from
stdin and produces canonical stdout records. Blank lines are ignored. `EXIT`
and `QUIT` terminate with status 0.

## Asset record

`id` (1..12 alphanumeric, `-`, `_`), `name` (1..20 printable characters),
`kind` (image, icon, shape, layer), `tag` (1..20 printable characters), and
`weight` (integer 0..1000, higher means more visually prominent).

## Commands

- `REGISTER id=E1 name=Sunset kind=image tag=warm weight=820` adds an asset.
  Every field is required and ids are unique.
- `UPDATE id=E1 weight=850` changes one or more of `name`, `kind`, `tag`,
  `weight`; `id` is mandatory and selects the target.
- `REMOVE id=E1` deletes an existing asset.
- `ROLLBACK n=2` restores the state before the last two successful mutations.
  `n` must be in `1..history-length`; a rollback is not itself journaled.
- `FILTER kind=image min=500 max=900` lists matches by ascending id. Keys are
  optional: `kind`, `tag`, `min`, `max`. An empty result prints `EMPTY`.
- `LEADERBOARD k=3` prints the top `k` assets by descending weight, breaking
  ties by ascending id, as `RANK ID WEIGHT NAME`.
- `STATS` prints integer statistics: `COUNT`, `TOTAL_WEIGHT`, `MEAN`, `MEDIAN`,
  `P90`, `P95`, `MAX`, `MIN`, `SPREAD`, `OUTLIERS`.
  Percentiles use the nearest-rank rule. Median of an even set is the floor of
  the two central values' average. An outlier lies outside `MEAN +/- 200`.

Successful mutations are saved as full snapshots in the journal. No wall clock,
randomness, external files, network, or floating point are used. Errors print
`ERR ARG`, `ERR TYPE`, `ERR RANGE`, `ERR EXISTS`, `ERR NOT_FOUND`, or
`ERR HISTORY` and never change state.
