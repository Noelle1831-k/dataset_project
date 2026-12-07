# Science Concept Visualizer — Model B protocol

Each stdin line is one command. Blank lines are ignored. Tokens are separated by
whitespace; string fields contain no spaces. Invalid commands print one `ERR <CODE>`
line and processing continues. `EXIT`, `QUIT`, or EOF stop the engine with status 0.

## Concept record
`id` is 1-16 letters/digits/underscore/hyphen (canonical uppercase). `field` is one of
PHYSICS, CHEMISTRY, BIOLOGY, ASTRONOMY, ECOLOGY, NEUROSCIENCE. `difficulty` is 1..100,
`depth` is 1..8, and `title` is 1..32 letters/digits/underscore/hyphen.
The integer visualization score is `150 + depth*30 + (100-difficulty)*2`.

## Commands
- `REGISTER id field difficulty depth title` — add a concept.
- `UPDATE id key=value ...` — keys: field, difficulty, depth, title. At least one.
- `REMOVE id` — delete a concept.
- `ROLLBACK n` — undo the last n successful mutations (1..journal size).
- `FILTER [id=..] [field=..] [minDepth=..] [maxDepth=..] [minDifficulty=..] [maxDifficulty=..] [sort=score|id|depth|difficulty] [limit=..]`
  Inclusive bounds; sort defaults to score (descending, id ascending tie-break), id asc,
  depth desc then id, difficulty asc then id. Limit defaults to 20, maximum 100.
- `LEADERBOARD k` — top k by score descending, id ascending, k 1..100.
- `REPORT` — count, distinct fields, floor mean, floor median, p90, max and min score.

`FILTER` prints `RESULT total=<matches> shown=<printed>` then
`CONCEPT id field difficulty depth score title`. `LEADERBOARD` prints
`RESULT count=<printed>` then `RANK rank id score`. `REPORT` prints
`REPORT count=.. fields=.. avgScore=.. medianScore=.. p90Score=.. maxScore=.. minScore=..`.

## Error codes
`ERR ARGS`, `ERR SYNTAX`, `ERR KEY`, `ERR BAD_ARG`, `ERR FIELD`, `ERR EXISTS`,
`ERR NOT_FOUND`, `ERR RANGE`, `ERR EMPTY`, `ERR COMMAND`.
