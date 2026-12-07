# VideoSubtitleSync — Model-B CLI specification

## Purpose
Manage subtitle alignment tracks for video assets. All scoring is integer-only.
Input is a whitespace-separated line protocol on stdin; output is one or more lines on stdout.
Blank lines are ignored. `EXIT` or `QUIT` stops the process with status 0; EOF also exits 0.
Every rejected line prints exactly one `ERR <CODE>` line and the session continues.

## Entity and score
A track is `{id, lang, cues, offset, confidence}`:
- `id`: 1..32 chars from `[A-Za-z0-9_-]`
- `lang`: 2..6 lowercase ASCII letters
- `cues`: integer 1..50000
- `offset`: integer -200000..200000 milliseconds
- `confidence`: integer 0..10000 basis points

`penalty = min(4000, abs(offset)//10)`, `bonus = min(1000, cues//10)`,
`score = clamp(confidence + bonus - penalty, 0, 10000)`.
Status is `SYNCED` when score >= 8000, `REVIEW` when score >= 5000, otherwise `CRITICAL`.

## Commands
- `REGISTER id=<id> lang=<lang> cues=<n> offset=<ms> confidence=<bps>`
  Creates a track. Duplicate id is `ERR EXISTS`.
- `UPDATE id=<id> [lang=<lang>] [cues=<n>] [offset=<ms>] [confidence=<bps>]`
  Updates one or more supplied fields. At least one field besides id is required.
- `REMOVE id=<id>` removes an existing track.
- `ROLLBACK steps=<1..50>` restores that many pre-mutation snapshots and consumes them.
  Too many steps is `ERR ROLLBACK_DEPTH`; rollback itself is not journaled.
- `FILTER [id=<id>] [lang=<lang>] [min_conf=<bps>] [max_conf=<bps>] [min_offset=<ms>] [max_offset=<ms>]`
  Inclusive predicates, AND semantics, at least one predicate. Results sort by id ascending.
  First line is `OK FILTER matches=<n>`, followed by one track line per match.
- `LEADERBOARD metric=<score|confidence|offset> limit=<1..50> [lang=<lang>]`
  Score/confidence sort descending; offset sorts by absolute value ascending.
  Ties always break by id ascending. First line is `OK LEADERBOARD metric=<m> count=<n>`.
- `REPORT` (no arguments) emits mean, lower median, P90 (index `((n-1)*90)//100`),
  minimum, maximum score, counters, and journal depth.

## Canonical output
`OK REGISTER id=<id> score=<n> status=<S>`
`OK UPDATE id=<id> score=<n> status=<S>`
`OK REMOVE id=<id> remaining=<n>`
`OK ROLLBACK steps=<n> tracks=<n>`
`OK FILTER matches=<n>` then `<id> lang=<l> cues=<n> offset=<o> conf=<c> score=<s> status=<S>`
`OK LEADERBOARD metric=<m> count=<n>` then `<pos> id=<id> value=<n> score=<n>`
`REPORT tracks=<n> mean_score=<n> median_score=<n> p90_score=<n> min_score=<n> max_score=<n> created=<n> removed=<n> history=<n>`
For an empty registry REPORT uses score zeros. FILTER with no matches emits no track lines.

## Error codes
`SYNTAX`, `DUP_ARG`, `TYPE`, `RANGE`, `UNKNOWN_KEY`, `MISSING_ARG`, `EXTRA_ARG`,
`EXISTS`, `NOT_FOUND`, `UNKNOWN_CMD`, `ROLLBACK_DEPTH`.
Unknown keys are rejected before missing/extra checks; numeric fields are decoded in the
order shown above. A successful mutation journals a full snapshot before changing state.
