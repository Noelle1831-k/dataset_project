# Code Duplication Finder

A deterministic stdin/stdout engine for registering normalized code blocks and
finding clone candidates. Every code block is a token sequence supplied by the
caller; similarity is measured with longest-common-subsequence (LCS) coverage.

## Commands

- `ADD <id> <file> <line> <tokens>`: register a block. `tokens` is a
  comma-separated list of 3..12 identifiers, each at most 16 characters.
  Output: `OK ADD <id>`.
- `UPDATE <id> <file> <line> <tokens>`: replace metadata and token sequence.
  Output: `OK UPDATE <id>`.
- `DELETE <id>`: remove a block. Output: `OK DELETE <id>`.
- `UNDO`: replay the inverse of the most recent successful ADD/UPDATE/DELETE.
  Output: `OK UNDO <KIND> <id>`.
- `DUP <threshold_bp> [limit]`: compare every pair. Score is
  `floor(10000 * LCS / max_len)`; keep scores at least the threshold. Default
  limit 20, permitted 1..100. Results sort by score descending, then first id,
  then second id. Each line is `PAIR <idA> <idB> <score> <lcs> <maxlen>`,
  followed by `END <count>`.
- `LIST <file_prefix> <min_line> <max_line>`: filter by prefix (`*` means all)
  and inclusive line range. Results sort by start line, file, id. Each line is
  `BLOCK <id> <file> <line> <ntok> <tokens>`, followed by `END <count>`.
- `STATS`: emit one summary line and `END 1`. Near duplicates use score 7000.
- `QUIT`: exit 0. EOF also exits 0. Blank lines are ignored.

## Validation and errors

Ids are 1..999999, lines 1..1000000000, thresholds 0..10000, and at most 256
blocks may be active. File names are at most 64 characters from
`A-Z a-z 0-9 _ . / -`. Every failure prints one `ERR <CODE>` line and does not
change state. Codes: `ARGS`, `NUM`, `ID`, `LINE`, `FILE`, `TOKENS`, `DUP_ID`,
`NOT_FOUND`, `CAPACITY`, `RANGE`, `LIMIT`, `HISTORY`, `UNKNOWN`, `PREFIX`.

History holds the latest 100 successful mutations. Undo of an empty history
prints `ERR HISTORY`.
