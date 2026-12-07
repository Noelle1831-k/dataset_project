# QuickStudy CLI Specification

QuickStudy stores concise non-fiction book summaries and exposes a deterministic
stdin-to-stdout line protocol. Blank lines are ignored. `QUIT` or EOF exits 0.
All errors are printed as `ERR <CODE>` and processing continues with exit code 0.

## Data model

Each summary has a case-sensitive ID, a title, a lower-case category, an integer
reading time in minutes (1..600), and an integer rating (1..5). Titles may
contain spaces. Fields in pipe commands are trimmed. IDs use only letters,
digits, underscore and hyphen, length 1..32. Categories use only letters,
digits, underscore and hyphen, length 1..30, and are normalized to lower case.
Titles are 1..120 characters after trimming. At most 200 summaries are stored.

## Commands

- `ADD id|title|category|minutes|rating` creates a summary. Duplicate ID is
  `ERR DUP_ID`. Invalid fields return specific `ERR` codes. Maximum capacity is
  `ERR LIMIT`.
- `UPDATE id|minutes|rating` changes reading time and rating. Missing ID is
  `ERR NOT_FOUND`.
- `DELETE id` removes a summary. Missing ID is `ERR NOT_FOUND`.
- `SEARCH keyword` finds summaries whose title or category contains the keyword
  case-insensitively. It prints `RESULTS n` then `S id|title|category|minutes|rating`
  for matches in ascending ID order.
- `TOP k` ranks summaries by score. Score is
  `rating * 100 + (600 - minutes) / 10` using non-negative integer floor division.
  Higher score comes first; ties use ascending ID. Prints `TOP n` then
  `R rank|id|score` for at most k entries. `k` must be 1..100.
- `PLAN category|budget` greedily selects category summaries by descending
  rating/minutes ratio (cross-multiplied), then descending rating, ascending
  minutes, ascending ID. An item is taken only if it fits the remaining budget.
  Prints `PLAN category|count|total_minutes|total_rating` then `P id|minutes|rating`
  in selection order. Budget is 1..10000.
- `STATS` prints `STATS count|avg_rating_x100|median_minutes_x2|total_minutes`
  followed by `CAT category|count|avg_rating_x100` in ascending category order.
  Averages use integer floor division; an empty store prints zeros.
- `UNDO` restores the full store snapshot taken before the most recent successful
  mutation and prints `OK UNDO operation|id`. With no history it prints
  `ERR NOTHING`.

## Success responses

`OK ADD id`, `OK UPDATE id`, `OK DELETE id`, plus the search, ranking, planning
and statistics formats above. All numeric output is integer-only.

## Error codes

`SYNTAX`, `UNKNOWN`, `INVALID_ID`, `INVALID_TITLE`, `INVALID_CATEGORY`,
`INVALID_MINUTES`, `INVALID_RATING`, `INVALID_LIMIT`, `INVALID_BUDGET`,
`DUP_ID`, `NOT_FOUND`, `LIMIT`, `NOTHING`.
