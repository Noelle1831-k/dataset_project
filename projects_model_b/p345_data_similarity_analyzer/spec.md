# Data Similarity Analyzer (Model B)

Stdin/stdout line protocol. Commands are case-insensitive; tokens are case-sensitive
field names (letters, digits, `_`, `-`, max 16 chars). Dataset ids are unique and
max 16 chars. A dataset holds 1..24 unique tokens; duplicates are collapsed.

Commands:
- REGISTER id token...  -> `OK REGISTER id n=N` (`ERR EXISTS` if present)
- UPDATE id token...    -> `OK UPDATE id n=N` (`ERR NOT_FOUND`)
- REMOVE id             -> `OK REMOVE id`
- INSPECT id            -> header `INSPECT id n=N` plus `TOKENS a,b,c`
- COMPARE id1 id2 metric -> `COMPARE id1 id2 metric SCORE`
- MATRIX metric         -> header `MATRIX metric n=N`, one row per id sorted asc,
  row `id score1 score2 ...` in the same sorted-id order.
- LEADERBOARD id metric k -> header `LEADERBOARD id metric k=K`, then
  `rank id score` sorted by score desc then id asc, excluding the target.
- FILTER id metric min max -> header with count/mean/median/p90/outliers,
  then `id score` for inclusive scores, score desc/id asc.
- ROLLBACK n -> restores the snapshot n mutations before the current state.
- EXIT/QUIT/EOF -> exit 0; blank lines ignored.

Scores are integer basis points 0..10000. Jaccard = |A∩B|*10000/|A∪B|.
Cosine uses binary presence vectors; no floating point is used:
score = isqrt((10000*dot)^2 / (|A|*|B|)). Empty sets are avoided by domain
validation. Invalid syntax, ranges, or missing entities print `ERR ...`, never crash.
