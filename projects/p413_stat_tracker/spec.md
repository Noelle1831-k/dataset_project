# Stat Tracker CLI Specification

Stat Tracker is a line-oriented, deterministic sports statistics engine. It reads
commands from standard input and writes one or more result lines to standard
output. Blank lines are ignored. Unknown or malformed commands print an `ERR`
line and never change engine state. The process always exits with status 0 when
it reaches EOF or reads `QUIT`.

## Commands

* `INIT` clears every player and the undo history.
* `ADD <id> <name> <goals> <assists> <saves>` registers a new player. The id is
  an integer from 1 through 1000000. The name is one non-whitespace token of at
  most 32 characters. All three metrics are integers from 0 through 1000000.
  The response is `OK ADD <id>`.
* `UPDATE <id> <goals> <assists> <saves>` replaces the three metrics of an
  existing player. The response is `OK UPDATE <id>`.
* `DEL <id>` removes an existing player and prints `OK DEL <id>`.
* `UNDO` restores the state before the most recent successful mutation and
  prints `OK UNDO`. If no history remains it prints `ERR UNDO`.
* `QUERY <metric> <min> <max>` lists players whose selected metric lies inside
  the inclusive range `[min, max]`. Metrics are `goals`, `assists`, `saves` and
  `points`, where points means goals + assists + saves. Results are ordered by
  ascending id as `PLAYER <id> <name> <goals> <assists> <saves>`. An empty
  result prints `NONE`.
* `RANK <metric> <k>` prints the best `k` players as
  `RANK <position> <id> <name> <value>`. Ranking sorts by metric descending,
  then id ascending. `k` is between 1 and 1000000. Positions start at 1. If the
  roster is empty, it prints `NONE`.
* `STATS` prints one aggregate line:
  `STATS <count> <goals> <assists> <saves> <points> <avg_goals> <avg_assists> <avg_saves> <avg_points>`.
  Averages use integer floor division over the player count. For an empty
  roster all numbers are zero.
* `QUIT` ends the session successfully.

## Errors

`ERR SYNTAX` means the command name is unknown or the token count is wrong.
`ERR ARG` means an integer, range, or name failed validation. `ERR METRIC`
means an unsupported metric name. `ERR DUP` means ADD used an existing id.
`ERR ID` means an update or delete referenced a missing id. `ERR UNDO` means
the history is empty. Invalid commands must leave the roster and history intact.

## Semantics and parity

All arithmetic is exact non-negative integer arithmetic. Total points are
computed as goals + assists + saves. Averages use floor division. Every
language uses the same insertion-independent, id-ascending scan order and the
same rank tie-break, so output is byte-for-byte identical across Python,
JavaScript, C++ and C.
