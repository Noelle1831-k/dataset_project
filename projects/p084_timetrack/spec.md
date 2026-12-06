# TimeTrack CLI Specification

TimeTrack is a deterministic line-protocol time-usage tracker. Each input line is a
command; blank lines are ignored; `QUIT` or EOF terminates with exit code 0. All
valid commands and recoverable errors print to stdout and keep exit code 0.

## Model

An activity entry has a unique `id`, a `category` and a whole number of `minutes`
in `0..1440`. IDs and categories are ASCII tokens of length `1..24` using letters,
digits, `-` and `_`. At most 4096 live entries are stored; the undo stack holds at
most 4096 records.

## Commands

| Command | Form | Success output |
|---|---|---|
| ADD | `ADD <id> <category> <minutes>` | `OK ADD <id>` |
| UPDATE | `UPDATE <id> <category> <minutes>` | `OK UPDATE <id>` |
| DEL | `DEL <id>` | `OK DEL <id>` |
| UNDO | `UNDO` | `OK UNDO <id>` |
| LIST | `LIST [<category|\*> [<offset> <limit>]]` | `ROW <id> <cat> <minutes>` rows then `END <rows>` |
| TOP | `TOP <k> [<category|\*>]` | `TOP <rank> <id> <cat> <minutes>` rows then `END <rows>` |
| CAT | `CAT <category>` | `CAT <cat> count=<n> total=<t> avg=<a> share=<bps>` |
| STATS | `STATS` | `STATS count=<n> total=<t> avg=<a> max=<mx> min=<mn> median=<md> cats=<k>` |
| QUIT | `QUIT` | no output, exit 0 |

`LIST` accepts 1 token (all entries), 2 tokens (category filter, `*` = all), or
4 tokens (filter plus zero-based `offset` and `limit`). 3 tokens is an error.
Offset is `0..1000000`, limit is `0..10000`. `TOP` accepts `k` in `1..100`; when
fewer than `k` rows exist all matching rows are printed. Unknown category filters
produce `END 0`, not an error.

## Ordering and arithmetic

* `LIST` and `CAT` statistics use ascending ID order (ASCII byte order).
* `TOP` ranks by minutes descending, then category ascending, then ID ascending.
* All arithmetic is exact integer arithmetic. Category `avg` is `total // count`
  and `share` is `total * 10000 // grand_total` (0 basis points when grand total
  is 0). `STATS` median is the lower median: sorted minutes at index
  `(count - 1) // 2`.
* Empty state: `STATS count=0 total=0 avg=0 max=0 min=0 median=0 cats=0`.

## Undo

Every successful ADD, UPDATE and DEL pushes the complete pre-state of that ID.
`UNDO` restores the most recent pre-state: it removes a newly added ID, or puts
back the prior category/minutes of an updated or deleted ID. Undo of an empty
stack prints `ERR EMPTY`. Undoing never changes any other entry.

## Errors

All errors print `ERR <CODE>` on stdout with exit code 0:

* `ERR CMD` unknown command
* `ERR ARG` wrong token count, malformed ID/category, bad offset/limit/k
* `ERR DUR` minutes not an integer in `0..1440`
* `ERR DUP` ID already exists
* `ERR NOID` ID does not exist
* `ERR FULL` entry capacity reached
* `ERR NOCAT` CAT category has no entries
* `ERR EMPTY` undo stack is empty

Validation order for mutations: token count, ID shape, category shape, minutes
range, existence/uniqueness, then capacity.
