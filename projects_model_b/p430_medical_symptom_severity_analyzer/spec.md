# Medical Symptom Severity Analyzer (Model B)

A headless stdin/stdout line engine. Each non-blank line is one command; commands are
case-insensitive and exit on `EXIT`, `QUIT` or EOF with code 0. All errors print an
`ERR <CODE>` line and processing continues.

## Model
Records have `id` (1..16 ASCII alnum, '-' or '_'), `symptom` (1..16 ASCII letters,
lower-cased), integer `severity` (0..100), integer `day` (1..366) and revision count.

## Commands
- `LOG id symptom severity day` creates a unique record (`ERR DUP` if present).
- `UPDATE id severity` changes severity and revision count.
- `REMOVE id` deletes a record.
- `INSPECT id` prints one record.
- `FILTER symptom min max` lists matching records by severity desc, day asc, id asc.
- `LEADERBOARD k` ranks symptoms by mean severity basis points desc, count desc, name asc.
- `REPORT symptom|ALL` prints count, mean basis points, median, min, max and spread.
- `ROLLBACK steps` undoes up to `steps` successful mutations (1..100).
- `EXIT` / `QUIT` stops.

All arithmetic is integer. `mean_bp = floor(sum(severity) * 10000 / count)`. Median of an
even count is the floor average of the two middle values. Bad syntax, arguments, bounds,
unknown ids and empty reports use stable ERR codes and exit code 0.
