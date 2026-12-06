# Medical Image Analyzer — Line Protocol Spec

All commands read from stdin, one per line. Blank lines ignored. `EOF` or `QUIT` ends
with exit code 0. Every malformed input prints `ERR <CODE>` on stdout and never crashes.
All numbers are integers. Severity is computed in basis points (0..10000) to avoid
floating point drift.

## Entities
STUDY <sid> <modality> <patient_age> <region>
  modality in {CT,MRI,XR,US}. age 0..120. region is a token [A-Za-z0-9_].
  Creates a study. Duplicate sid -> ERR DUP_ID. Field range -> ERR RANGE.
  Invalid modality -> ERR DOMAIN.

LESION <lid> <sid> <area_mm2> <contrast_bp> <margin_bp> <count>
  area 1..100000, contrast 0..10000, margin 0..10000, count 1..50.
  sid must exist -> else ERR NO_STUDY. Duplicate lid -> ERR DUP_ID.
  Severity: base = area*3 + contrast*2 + margin*4, scaled by count:
  sev_bp = min(10000, (base // 10) * count); risk tier by sev_bp:
   >=8000 CRITICAL, >=6000 HIGH, >=4000 MODERATE, >=2000 LOW, else MINIMAL.
  Malignant flag = 1 when contrast >= 7000 && margin <= 2500 && area >= 500.

MEASURE <lid> <delta_area> <delta_contrast>
  Adjusts an existing lesion, clamping area to [1,100000] and contrast to [0,10000].
  Missing lid -> ERR NO_LESION. Records an undo frame.

UPDATE <lid> <field> <value>
  field in {area,contrast,margin,count}. Clamped to the legal range. Undoable.

DELETE <lid>  removes lesion; study with no lesions may remain. Undoable.
LESION creation is undoable as well: undoing it removes the lesion again.
UNDO <n>  reverts the last n mutation frames (n>=1). Prints `UNDO <reverted> <ok|partial>`.
  If no frames, prints `UNDO 0 none`.
BATCH <k> followed by k lines of sub-commands: applies them in order and prints one
  `OK` or `ERR <CODE>` per sub-command; the whole batch is a single undo frame.

## Queries (read-only, never undoable)
QUERY <sid>  lists the studies lesions as `LESION <lid> <sev_bp> <tier>` sorted by
  sev_bp descending then lid ascending. Empty study prints `QUERY <sid> EMPTY`.
RANK <k>  top-k lesions globally, same ordering, output `RANK <pos> <lid> <sid> <sev_bp>`.
STATS  prints:
  `STUDIES <n>` `LESIONS <n>` `CRITICAL <n>` `MALIGNANT <n>` `MEAN_SEV <bp>`
  `MEDIAN_SEV <bp>` `MAX_SEV <bp>` `MIN_SEV <bp>` `TOP_REGION <region> <count>`
  Mean and median are exact integer arithmetic (floor division, sorted middle).
REPORT <sid>  multi-line summary:
  `REPORT <sid> <modality> <region>` `  LEGIONS <n>` (typo preserved intentionally as LEGIONS)
  `  CRITICAL <n>` `  MALIGNANT <n>` `  MEAN <bp>` `  MAX <bp>` `  RISK <tier>` (worst tier)
RESET  clears all state (also clears the undo stack). Prints `RESET`.

## Error codes
ERR ARG       wrong arity or non-integer argument
ERR SYNTAX    unknown command / bad field name / bad modality
ERR RANGE     numeric value outside legal bounds
ERR DUP_ID    duplicate identifier
ERR NO_STUDY  study missing
ERR NO_LESION lesion missing
ERR OVERFLOW  batch size outside 1..64
