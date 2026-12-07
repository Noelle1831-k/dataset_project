# SportGame Progress Tracker

Pure stdin -> stdout line protocol. Blank lines are ignored, `QUIT` (or EOF)
terminates with exit code 0. Every rejected line prints `ERR <CODE>` and the
session continues with exit code 0.

## Entry fields

| field   | range            | notes                          |
|---------|------------------|--------------------------------|
| sid     | 1 .. 999999      | unique positive integer id      |
| sport   | 1..12 chars      | lowercase a-z only              |
| game    | 1..12 chars      | lowercase a-z or 0-9            |
| score   | 0 .. 1000        | integer points                  |
| minutes | 0 .. 600         | integer minutes played          |
| stat    | 0 .. 100         | integer auxiliary statistic      |

Capacity: 5000 live entries, 200 retained undo records.

## Commands

- `INIT` -> `OK INIT`
- `ADD sid sport game score minutes stat` -> `OK ADD <sid> <composite>`
- `UPD sid score minutes stat` -> `OK UPD <sid> <composite>`
- `DEL sid` -> `OK DEL <sid>`
- `UNDO` -> `OK UNDO <kind> <sid>` (kind is INIT/ADD/UPD/DEL; `OK UNDO INIT 0`)
- `RANK <sport> <k>` or `RANK <sport> <game> <k>`
  -> header `RANK <sport> <game|*> k=<k> n=<n>`
     then rows `<pos> <sid> <game> <composite>` with `1 <= pos <= n`,
     `n = min(k, candidates)`.
- `STATS <sport>` ->
  `STATS <sport> n=<n> min_total=<t> score_total=<s> mean_score=<m>
   median_score=<md> best_score=<b> elite=<e> eff=<ef>`

## Composite index (all integer, non-negative)

    den      = minutes > 0 ? minutes : 1
    composite = score * 100 + stat * 10 + (score * 600) / den    (floor)

## Ranking order

1. composite descending
2. minutes ascending
3. sid ascending

## Statistics

- `mean_score = score_total / n` (floor)
- `median_score`: sorted scores, odd -> middle, even -> `(a + b) / 2` (floor)
- `best_score`: maximum score
- `elite`: count of entries with `score >= 800`
- `eff = score_total * 1000 / max(min_total, 1)` (floor)

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR NOTFOUND`,
`ERR FULL`, `ERR SPORT`, `ERR GAME`, `ERR UNDO`, `ERR UNKNOWN`.
