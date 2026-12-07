# Medical Symptom Analyzer

A deterministic stdin/stdout engine for a small medical knowledge base. Each
condition has a unique id, a display name, a severity from 1 to 5, an integer
cost in cents, and a non-empty comma-separated symptom set. Commands are read
one per line; blank lines are ignored and `QUIT` or EOF exits with status 0.

## Commands

- `ADD_COND id name severity cost symptoms` creates a condition.
- `UPDATE_COND id name severity cost symptoms` replaces all fields.
- `DEL_COND id` deletes a condition.
- `ANALYZE patient symptoms` records a case and ranks matching conditions.
- `LIST` lists all conditions; `LIST min max` filters severity inclusively;
  `LIST SYM symptom` selects conditions containing one symptom.
- `STATS` prints global counters and averages; `STATS patient` prints a case
  summary for that patient.
- `HISTORY [k]` shows up to k remaining actions, newest first.
- `UNDO` reverses the most recent action and prints its kind and target.

## Matching and ranking

For a case symptom set S and condition symptom set C, `match_bps` is
`10000 * |S intersect C| / |S union C|`, using floor division on non-negative
integers. Only conditions with a non-empty intersection are candidates. They
are sorted by decreasing match_bps, then decreasing severity, then increasing
cost, then ascending condition id. At most five candidates are printed.

## Output protocol

```
OK ADD <id>
CASE <case_id> <patient> <symptom_count>
MATCH <cond_id> <name> <match_bps> <severity> <cost>
NONE
COND <id> <name> <severity> <cost> <symptoms>
END <count>
STATS conditions=<n> symptoms=<n> cases=<n> avg_severity=<n> avg_cost=<n> top_condition=<id|->
PSTATS <patient> cases=<n> symptoms=<n> avg_match=<n> top_condition=<id|->
ACT <seq> <kind> <entity>
UNDO <kind> <entity>
ERR <CODE>
```

Every invalid line prints a single `ERR <CODE>` line and leaves the database
unchanged. Error codes are `SYNTAX`, `ARG`, `RANGE`, `DUP_ID`, `NOT_FOUND`,
`NO_HISTORY`, `UNKNOWN_CMD`, and `EMPTY`. All arithmetic is integer based and
all output is deterministic.
