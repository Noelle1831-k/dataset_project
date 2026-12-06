# Headline Trends (p490_headline_trends)

Line protocol, stdin -> stdout. Blank lines are ignored, `QUIT` or EOF exits 0.
Every invalid input prints one `ERR <CODE>` line and exit code stays 0.

## State
Each article: `id`, `category`, `sentiment` (basis points, -10000..10000),
`views` (>= 0), `reactions` (>= 0), `title` (remaining tokens joined by one space),
`created_at` (clock value when added). A monotonic `clock` starts at 0 and is
incremented by every successful ADD / VIEW / REACT / DEL. UNDO does not move it.

## Trending score (pure integer, non-negative)
```
age      = clock - created_at            (>= 0)
fresh    = max(0, 5000 - age * 7)
engage   = views * 100 + reactions * 50
quality  = max(0, 1000 + trunc10(sentiment))
score    = (engage * quality) // 1000 + fresh
```
`trunc10(x)` divides by 10 truncating toward zero (explicit sign handling).

## Commands
- `ADD <id> <category> <sentiment_bp> <views> <title...>` -> `OK ADD <id> <score>`
- `VIEW <id> <n>` -> `OK VIEW <id> <views> <score>`
- `REACT <id> <bp>` -> `OK REACT <id> <clamped_sentiment> <score>`
- `DEL <id>` -> `OK DEL <id>`
- `TREND <k>` -> `TREND <m>` then `i id score` per line (score desc, id asc)
- `LIST <category|*> <min_score>` -> `LIST <m>` then `i id score` (score desc, id asc)
- `SCORE <id>` -> `SCORE <id> <score> <views> <sentiment> <reactions> <age> <category>`
- `RELATE <id> <k>` -> `RELATE <m>` then `i id jaccard_bp`
  (same category, keyword Jaccard in bp, desc, id asc, self excluded, only overlap > 0)
- `STATS` -> `STATS <articles> <total_views> <mean_sent_bp> <median_score> <top_category>`
  (top category = max total views, tie -> lexicographically smallest, `none` if empty;
   median of even count = floor mean of the two middles; mean sentiment truncates toward zero)
- `UNDO` -> `UNDO <OP> <id>` (OP in ADD/DEL/UPD) or `ERR EMPTY_HISTORY`

## Validation & error codes
id: 1..16 chars, `[A-Za-z0-9_]`. category: 1..12 chars, `[a-z-]`.
title: at least one token. Integers strictly parsed, no `+`, no spaces.
`ERR BAD_CMD`, `ERR BAD_ARGS`, `ERR BAD_ID`, `ERR BAD_CATEGORY`, `ERR BAD_NUM`,
`ERR BAD_SENT` (range), `ERR BAD_VIEWS` (negative), `ERR DUP_ID`, `ERR NO_ID`,
`ERR BAD_K` (k < 1), `ERR EMPTY_HISTORY`.

History keeps at most 256 frames (oldest dropped).
