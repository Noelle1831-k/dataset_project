# Medical Condition Tracker Lite -- Model B spec

## Protocol
One command per line on stdin, canonical output on stdout. Blank lines are ignored.
`EXIT`, `QUIT`, or EOF terminates with status 0. Failures print `ERR <CODE>` and never
change state. Commands are case-insensitive; identifiers and symptom names are kept
verbatim. Integers are strict decimal tokens (optional leading minus, no plus sign).

## State
A condition has id, name, severity 1..10, duration 0..3650 days, update count,
and represented symptom logs (name, severity 1..10, minutes 0..1440).
A journal entry stores the full condition state immediately before each successful
mutation. ROLLBACK n undoes the newest n journal entries, restoring registry state.

## Commands
- `REGISTER id name severity duration` -- create; duplicate is `ERR CONFLICT`.
- `UPDATE id severity duration` -- replace measurements, increment updates.
- `LOG id symptom severity minutes` -- append a symptom event.
- `REMOVE id` -- remove an active condition.
- `ROLLBACK n` -- undo n mutations; n > history is `ERR EMPTY`.
- `FILTER min_severity min_duration` -- inclusive predicate, sorted by severity
  descending, duration descending, then id ascending.
- `REPORT ALL|<id>` -- aggregate summary and top three burdens, or one detail row.

## Exact integer formulas
`band`: severity >= 7 HIGH, severity >= 4 MODERATE, otherwise LOW.
`avg_symptom_x100 = symptom_severity_sum * 100 // log_count` (0 when no logs).
`burden = severity*100 + duration*2 + log_count*25 + symptom_severity_sum*10
          + symptom_minutes_sum//10`.
Report averages use non-negative floor division only. Output has no floats.

## Errors
ERR UNKNOWN_COMMAND, ERR SYNTAX, ERR ARG, ERR CONFLICT, ERR NOT_FOUND, ERR EMPTY,
ERR RANGE. Every protocol error keeps exit status 0.
