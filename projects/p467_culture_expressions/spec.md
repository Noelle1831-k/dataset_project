# Culture Expressions CLI Specification

Culture Expressions is a deterministic stdin/stdout engine for curating a global
catalogue of music, dance, art, and storytelling traditions. Blank lines are ignored.
`QUIT` or end of input exits with status 0. Every malformed request prints exactly
`ERR <CODE>` and does not terminate the session.

## Record

Each expression has six fields: `id`, `culture`, `form`, `title`, `duration`, and
`rating`. Forms are `music`, `dance`, `art`, or `story`. Identifiers and textual
tokens contain ASCII letters, digits, `_`, or `-`; identifiers must begin with an
alphanumeric character. Duration is an integer from 1 through 600 seconds; rating is
an integer from 0 through 100. The store holds at most 200 records.

## Commands

* `ADD <id> <culture> <form> <title> <duration> <rating>` creates a record.
  Duplicate identifiers are rejected. Output: `OK ADD <id>`.
* `UPDATE <id> <field> <value>` changes `culture`, `form`, `title`, `duration`, or
  `rating`. Output: `OK UPDATE <id> <field> <normalized-value>`.
* `REMOVE <id>` deletes a record. Output: `OK REMOVE <id>`.
* `LIST [culture=<name>] [form=<form>] [maxdur=<n>] [minrating=<n>]` lists matching
  records in ascending identifier order. The first line is `COUNT <n>`; each record
  follows as `REC <id> <culture> <form> <title> <duration> <rating>`.
* `RANK <form|*> <k>` ranks matching records by descending rating, then ascending
  duration, then ascending identifier. It prints `TOP <m>` followed by
  `RANK <position> <id> <rating> <duration>`, where position begins at 1 and
  `m = min(k, matches)`. `k` is in 1..200.
* `STATS` prints one line:
  `STATS count=<n> total_duration=<d> avg_rating=<a> median_rating=<m> cultures=<c> top_form=<f>`.
  Average and median use integer values; median is the lower median. `top_form` uses
  frequency and then lexicographic order; an empty store reports form `none`.
* `UNDO` reverts the most recent successful ADD, UPDATE, or REMOVE, including
  repeated undos. Output: `OK UNDO <add|update|remove> <id>`.

## Error Codes

`SYNTAX`, `CMD`, `ID`, `CULTURE`, `FORM`, `TITLE`, `DURATION`, `RATING`, `DUP`,
`CAPACITY`, `NOT_FOUND`, `FIELD`, `FILTER`, `RANGE`, and `NO_HISTORY`. Successful
commands always print to stdout; invalid requests never abort the process.
