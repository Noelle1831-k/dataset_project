# Code Style Checker (Model B)

Deterministic stdin-to-stdout audit engine. Input is one command per line; blank
lines are ignored and `EXIT` or `QUIT` ends the stream with status 0.

## Commands
- `REGISTER <id> <path> <lang> <lines>` registers a source file.
  IDs use `F` plus 1-6 digits; langs are `PY`, `JS`, `CPP`, or `C`.
- `AUDIT <id> <indent> <naming> <unused> <docs>` records non-negative violation
  counts and recalculates the file score.
- `REMOVE <id>` deletes the entity and records an undo checkpoint.
- `FILTER [key=value ...]` filters by `id`, `path`, `lang`, `grade`, `status`,
  `min_score`, `max_score`; controls are `sort`, `order`, and `limit`.
- `LEADERBOARD [K] [lang=PY]` ranks audited files by score, path, then ID.
- `REPORT [id]` prints aggregate statistics or one file's detail.
- `ROLLBACK <S#>` restores the state captured by the journal checkpoint.

## Scoring
Weighted debt = `indent*12 + naming*18 + unused*25 + docs*30`. Penalty is
`min(10000, (weighted*100)//lines)` in basis points. Score is `10000-penalty`.
Grades: A >= 9300, B >= 8500, C >= 7500, D >= 6000, otherwise F. A file with no
violations is CLEAN, score < 7000 is BLOCK, and the remaining files are REVIEW.
Pending files have score -1, grade `-`, and status `PENDING`.

Every successful mutation captures the pre-mutation state as `S1`, `S2`, ... .
`ROLLBACK <S#>` restores that state and itself becomes undoable. Invalid input
prints `ERR <CODE>` and execution continues. The process always exits 0.
