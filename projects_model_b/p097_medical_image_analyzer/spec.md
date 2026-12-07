# Medical Image Analyzer (Model B)

Line-oriented stdin/stdout engine for registering imaging studies, recording
findings, deriving deterministic severity, generating reports, filtering,
ranking, and rolling back state.

## Commands

- `REGISTER id=<id> modality=<CT|MR|XR|US> region=<HEAD|CHEST|ABDOMEN|PELVIS|SPINE> quality=<0..100>`
- `FIND id=<id> type=<NODULE|MASS|CALC|FRACTURE|OPACITY> size=<1..200> confidence=<0..10000>`
- `ANALYZE id=<id>`
- `REPORT id=<id>` (requires a prior ANALYZE after the latest FIND)
- `FILTER [modality=..] [region=..] [status=REGISTERED|ANALYZED] [minScore=..] [maxScore=..]`
- `LEADERBOARD top=<1..20> [modality=..] [region=..]`
- `ROLLBACK steps=<1..64>`
- `INSPECT id=<id>`
- `REMOVE id=<id>`
- `EXIT` or `QUIT` (also EOF) ends with status 0.

Blank lines are ignored. Unknown commands and malformed fields emit exactly
`ERR SYNTAX`. Valid syntax with out-of-range values emits `ERR RANGE`; missing
entities emit `ERR NOT_FOUND`; duplicate registration emits `ERR DUPLICATE`;
history/empty-set failures emit `ERR EMPTY`; report-before-analysis emits
`ERR STATE`. All errors still exit 0.

## Severity arithmetic

For a finding, with `s = min(size, 100)`, risk points are:

    points = (confidence * (100 + s)) // 1000

A study score is the sum of its finding points, capped at 9999. Grades are:
`NORMAL` (0), `LOW` (1..250), `MODERATE` (251..750), `HIGH` (751..1500),
`CRITICAL` (>1500). Alerts are fixed-order tokens joined by `|`:
`PRIORITY` (confidence >= 9000 and size >= 20), `HIGH_BURDEN` (score >= 1500),
`CRITICAL` (grade CRITICAL), `LOW_QUALITY` (quality < 50); otherwise `NONE`.

Filters and leaderboards sort by score descending then id ascending. Reports
and inspections use stable finding numbering from 1.
