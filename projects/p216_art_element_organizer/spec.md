# Art Element Organizer

A deterministic stdin/stdout metadata engine for a graphics asset library.
Every line is one command. Blank lines are ignored. `QUIT` or EOF exits 0.
Errors are printed as `ERR <CODE>` and never terminate the process.

## Commands

- `ADD <id> <category> <weight> <tags>` creates an asset. Tags are a comma
  separated list, or `-` for no tags. At most 8 unique tags.
- `UPDATE <id> <weight> <category> <tags>` replaces the mutable fields.
- `TAG <id> <tag>` appends one label to an existing asset.
- `REMOVE <id>` deletes an asset.
- `LIST [category] [tag]` lists assets in ascending id order. Use `*` as a
  wildcard category or tag; omitted filters also mean wildcard.
- `RANK <k> [tag]` ranks assets by weight descending, then id ascending.
- `STATS [category]` reports integer totals, floor mean, extremes, and tag
  histogram ordered by count descending then tag ascending.
- `UNDO` restores the snapshot before the most recent successful mutation.

Identifiers are 1..32 characters from ASCII letters, digits, `_`, and `-`.
Categories and tags use the same character set and are at most 16 characters.
Weights are integers in 0..10000. Snapshot depth is 40.

## Output

Success starts with `OK`; query commands then emit one record per line.
`LIST` records use `ASSET <id> <category> <weight> <tags>`.
`RANK` records use `RANK <position> <id> <weight>`.
`STATS` first line is `OK STATS <count> <total> <mean> <min> <max>` and then
one `TAGCOUNT <tag> <count>` per tag. Empty aggregates use zero values.

Error codes: `ERR UNKNOWN_CMD`, `ERR ARGS`, `ERR INPUT`, `ERR WEIGHT`,
`ERR RANGE`, `ERR DUP_ID`, `ERR NO_ID`, `ERR DUP_TAG`, `ERR NO_UNDO`.
