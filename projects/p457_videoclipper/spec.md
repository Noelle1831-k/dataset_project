# VideoClipper CLI Specification

A deterministic stdin/stdout clip manager. Each non-blank line is one command and
produces exactly one response (except LIST/RANK, which emit one line per item or
`NONE`). Invalid input never crashes: it prints `ERR <CODE>` and processing
continues. EOF or `QUIT` exits with status 0.

## State

A clip has a unique id, source label, inclusive start/end milliseconds, and
duration `end - start`. All times are integers in `[0, 1000000]`. Live clips are
the clips currently stored. Every successful ADD, TRIM, or DELETE is recorded in
a bounded undo history; UNDO is not itself undoable.

## Commands

- `ADD <id> <source> <start> <end>`: create a clip. Ids/sources allow ASCII
  letters, digits, `_`, `.`, `-`, `:` (id <= 32 chars, source <= 64). Ends must
  be greater than starts. Reply `OK <id> <duration>`.
- `TRIM <id> <start> <end>`: replace the range, but only with a sub-range of the
  clip's current range. Reply `OK <id> <duration>`.
- `DELETE <id>`: remove a live clip and remember it. Reply `OK <id>`.
- `UNDO <n>`: roll back the last n mutations. n must not exceed history size.
  Reply `OK <n>`.
- `LIST <min_duration> <max_duration>`: list matching clips in ascending id
  order as `CLIP <id> <source> <start> <end> <duration>`; print `NONE` if empty.
- `RANK <k>`: print up to k clips as `RANK <position> <id> <duration>`, ordered
  by duration descending, start ascending, then id ascending.
- `STATS`: print `STATS count=<n> total=<sum> mean=<floor> median=<exact>
  min=<min> max=<max>`. Median of an even count is the floor of the two middle
  durations' sum divided by two.
- `QUIT`: exit 0; extra arguments are `ERR ARG`.

## Errors

`ERR ARG` malformed token/count/integer, `ERR RANGE` domain violation,
`ERR DUP` duplicate id, `ERR NOTFOUND` missing id, `ERR UNDO` infeasible undo,
`ERR CMD` unknown command. No floating point is used.
