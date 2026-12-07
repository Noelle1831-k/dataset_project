# QuickStudy CLI — Protocol Specification

One command per line on stdin, one or more result lines on stdout. Blank lines are
ignored. `EXIT`, `QUIT`, or EOF stops the engine with exit code 0. Every invalid
input prints exactly `ERR <CODE>` and the session continues.

## Record fields

| field    | type | bounds        | notes                          |
|----------|------|---------------|--------------------------------|
| id       | word | 1..32 chars    | letters, digits, `_`, `-`      |
| title    | word | 1..48 chars    | printable ASCII except `=`     |
| category | word | 1..20 chars    | letters, digits, `_`, `-`      |
| pages    | int  | 1..5000       |                                |
| rating   | int  | 0..10000      | basis points, integer only      |
| minutes  | int  | 1..1440       | reading time                   |

Arguments are `key=value` tokens separated by whitespace. Unknown keys, missing
keys, duplicate keys, and out-of-range values yield `ERR ARG`. Malformed tokens
(no `=`, empty key or value) yield `ERR SYNTAX`.

## Commands

- `ADD id=.. title=.. category=.. pages=.. rating=.. minutes=..` -> `OK added id=<id>`
- `UPDATE id=.. [title=..] [category=..] [pages=..] [rating=..] [minutes=..]`
  (at least one mutable field) -> `OK updated id=<id>`
- `REMOVE id=..` -> `OK removed id=<id>`
- `ROLLBACK` -> `OK rollback id=<id> op=<ORIGINAL_OP>`; undoes the newest mutation.
- `FILTER [category=..] [term=..] [min_rating=..] [max_rating=..]
  [min_minutes=..] [max_minutes=..]`
  emits matching `ROW id=.. title=.. category=.. pages=.. rating=.. minutes=..`
  sorted by rating DESC, minutes ASC, id ASC, then `COUNT <n>`.
- `LEADERBOARD k=<1..100> [category=..]` emits `RANK <r> id=.. rating=<bp>`
  for the top k by the same ordering, then `COUNT <n>`.
- `REPORT [category=..]` emits
  `REPORT count=<n> pages=<sum> minutes=<sum> mean_rating=<floor> median_rating=<m> min_rating=<m> max_rating=<m>`.
  Median of an even-sized set is the floor of the two central values.

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR CMD`, `ERR DUP`, `ERR NOTFOUND`, `ERR EMPTY`,
`ERR FULL`. `ROLLBACK` with an empty journal yields `ERR EMPTY`. The journal keeps
at most 4096 mutations.

## Arithmetic guarantees

All values are non-negative scaled integers. `mean_rating` uses floor division
`total_rating // count`. No floating point is ever used.
