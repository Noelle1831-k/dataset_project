# Language Learning Tracker (Model B)

A deterministic stdin/stdout engine. Commands use canonical whitespace tokens.
Unknown syntax or invalid values print `ERR SYNTAX`, `ERR BAD_ARG`, `ERR DUPLICATE`,
`ERR NOT_FOUND`, `ERR PAUSED` or `ERR EMPTY` and keep exit status 0. Blank lines
are ignored; `EXIT`, `QUIT` or EOF terminates successfully.

## Commands

- `REGISTER <id> <name> <target_minutes>` creates an active learner. IDs are
  1..16 alphanumerics/underscores; names are 1..24 letters/digits/hyphens/underscores;
  targets are 1..10000.
- `LOG <id> <minutes> <vocab> <grammar>` adds a session. Minutes are 0..1440,
  vocabulary and grammar gains are 0..1000. Paused learners reject logging.
- `UPDATE <id> <field> <value>` changes `name`, `target` (1..10000) or `status`
  (`active` or `paused`).
- `REMOVE <id>` deletes a learner.
- `ROLLBACK <steps>` restores snapshots for the last 0..1000 mutations.
- `REPORT <id>` prints one dashboard record.
- `REPORT ALL [status=x] [min_minutes=n] [max_minutes=n] [sort=x] [dir=x]`
  filters inclusive ranges, sorts with ID as the final tie-break, prints `ROW`
  records and one `SUMMARY` rollup (`id|minutes|vocab|grammar|progress` sort keys).
- `LEADERBOARD <minutes|vocab|grammar|mastery> <k>` prints up to k ranked rows,
  largest value first and ID ascending on ties.

Progress is exact basis points: `min(10000, minutes * 10000 // target)`.
Mastery is `min(10000, (vocab * 30 + grammar * 50 + minutes * 8) // 10)`.
Counters, means, medians and nearest-rank p90 are all integer/floor operations.
