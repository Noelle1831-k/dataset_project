# Medical Symptom Severity Analyzer

A line-protocol CLI that tracks symptom entries. Each entry has an integer id,
a symptom name, a day number, a severity (0..10), and a duration in minutes.
Input is read from stdin until EOF or `QUIT`; blank lines are ignored. Every
invalid operation prints one `ERR <CODE>` line and processing continues.

## Commands

- `LOG <sym> <day> <severity> <duration>` -> `OK LOG <id>`
  Creates an entry. Duplicate `sym`+`day` is `ERR DUP`.
- `UPDATE <id> <severity> <duration>` -> `OK UPDATE <id>`
  Replaces severity/duration; unknown id is `ERR NOTFOUND`.
- `DELETE <id>` -> `OK DELETE <id>`; unknown id is `ERR NOTFOUND`.
- `UNDO` -> `OK UNDO <KIND> <id>` rolls back the most recent mutation.
  Empty history is `ERR EMPTY_HISTORY`.
- `LIST <sym|*> <from_day> <to_day>` prints `ROW ...` lines (day asc, id asc)
  followed by `COUNT <n>`.
- `RANK <k> [sym]` prints the best k entries by severity desc, duration desc,
  day asc, id asc as `RANK <pos> <id> <sym> <day> <sev> <dur>` then `COUNT <m>`.
- `STATS <sym|*>` prints one aggregate line with count, mean_x100, median_x100,
  min, max, durations, first/last day, delta, band counts, peak day, span.

## Errors

`ERR SYNTAX` (unknown command or wrong arity / non-integer), `ERR ARG`
(out-of-domain day, severity, duration, or rank k), `ERR SYM` (bad symptom),
`ERR RANGE` (from_day > to_day), `ERR NOTFOUND`, `ERR DUP`, `ERR CONFLICT`,
`ERR EMPTY_HISTORY`.

All arithmetic is integer-only. Means and medians are severity values scaled by
100 and floored. No wall clock, randomness, files, or network are used.
