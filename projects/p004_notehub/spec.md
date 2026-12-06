# NoteHub CLI Contract

Input is a line protocol on stdin. Blank lines are ignored. `QUIT` or EOF exits 0.
Tokens are separated by whitespace. Invalid commands print one `ERR <CODE>` line and
processing continues.

## Note fields
`id` and `title` are 1..32 characters of ASCII letters, digits, `_` or `-`.
`lang` is one of py, js, cpp, c, java, go, rust, ts. `topic` uses the token rule.
`score` is an integer in 0..100. `lines` is an integer in 1..1000000.

## Commands
- `ADD id title lang topic score lines` -> `OK ADD <id> <total>`
- `UPDATE id score lines` -> `OK UPDATE <id> <oldscore> <newscore>`
- `DEL id` -> `OK DEL <id> <total>`
- `BATCH lang delta` -> `OK BATCH <changed> <total>`; atomically adjusts every note
  of that language by signed `delta` (-100..100), clamping scores to 0..100.
  Only notes whose score actually changes count as changed.
- `UNDO` -> `OK UNDO <ACTION> <id|*>`, reversing the latest mutating command.
- `QUERY lang topic minScore maxScore` -> `OK QUERY <n>` then one
  `NOTE id title lang topic score lines` per match, then `END <n>`. `*` wildcard
  is accepted for lang and topic. Results sort by score descending, then id ascending.
- `TOP k lang` -> `TOP <requested>` then `RANK <position> <id> <score> <lines>`
  for at most k notes (1..100), sorted score desc, lines desc, id asc, then `END <n>`.
  `*` selects all languages.
- `STATS` -> `OK STATS <n> <lines> <avg> <median> <max> <min>`, then
  `LANGS <py> <js> ...` in fixed language order. Empty store reports zeroes.

## Error codes
`ERR UNKNOWN`, `ERR ARGS`, `ERR VALUE`, `ERR EXISTS`, `ERR NOT_FOUND`,
`ERR NO_HISTORY`, `ERR CAPACITY`. Every error exits with status 0.
