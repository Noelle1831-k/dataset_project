# Medical Symptom Tracker Lite (Model-B)

Line protocol on stdin -> stdout. Blank lines are ignored. Unknown or malformed
input yields a single `ERR <CODE>` line and processing continues. `EXIT`, `QUIT`
or EOF ends the session with exit code 0.

## Fields

All arguments are `key=value` tokens. `patient` and `symptom` are normalised to
lowercase and accept letters, digits, `-` and `_` (length 1..32). `severity` is
an integer in `1..10`, `duration` an integer minute count in `0..1440`.

## Commands

| Command | Arguments | Success output |
| --- | --- | --- |
| `LOG` | `id patient symptom severity duration` | `OK LOG <sid> <sev> <dur>` (+ `ALERT <sid> sev=<n>` when sev>=8) |
| `UPDATE` | `id` + at least one of `severity duration` | `OK UPDATE <sid> <sev> <dur> <rev>` (+ alert line) |
| `REMOVE` | `id` | `OK REMOVE <sid>` |
| `FILTER` | any of `patient symptom min_sev max_sev` | `FILTER <count>` then `ITEM <sid> <pat> <sym> <sev> <dur> <rev>` |
| `REPORT` | exactly one of `patient symptom` | `REPORT <key>=<v> count=<n> avg_sev_bp=<bp> max_sev=<m> total_dur=<t> med_dur=<md> p90_dur=<p>` |
| `LEADERBOARD` | optional `symptom`, optional `k` (1..50, default 5) | `LEADERBOARD <n>` then `RANK <i> <patient> <avg_sev_bp> <count>` |
| `ROLLBACK` | `n` in `1..1000` | `OK ROLLBACK <applied>` |

Ordering: `FILTER` sorts by severity desc, duration desc, sid asc.
`LEADERBOARD` sorts by average severity basis points desc, entry count desc,
patient asc.

## Arithmetic

`avg_sev_bp = sum(severity) * 1000 // count` (non-negative floor division).
`med_dur` is the middle duration for odd counts and the floor of the mean of the
two middle values for even counts. `p90_dur` uses nearest-rank indexing
`(90 * count + 99) // 100 - 1`. All values are integers; no floats are used.

## Errors

`ERR SYNTAX`, `ERR BAD_ARG`, `ERR NOT_FOUND`, `ERR DUP_ID`, `ERR EMPTY`,
`ERR LIMIT`. Every error line is followed by normal processing and exit code 0.

## History

Mutations are journaled with their prior snapshot. `ROLLBACK n` undoes at most
`n` most recent mutations and reports how many were applied.
