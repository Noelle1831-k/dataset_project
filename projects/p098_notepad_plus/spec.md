# Notepad Plus — Headless Editing Engine

The engine reads a line protocol from standard input and writes one or more result
lines for every accepted command. Blank lines are ignored. The process exits with
code 0 on end of input or on `QUIT`; invalid input never crashes the engine.

Documents have a positive integer id, a single-word title, and zero or more text
lines. Line positions are zero-based. All arithmetic is exact integer arithmetic.
Commands are case-sensitive and arguments are separated by spaces or tabs.

## Commands

- `OPEN <id> <title>` creates a document. A duplicate id yields `ERR EXISTS`.
- `WRITE <id> <pos> <text...>` replaces line `pos`, or appends when `pos` equals
  the line count. Positions beyond the line count yield `ERR RANGE`. The one
  separator immediately after `pos` is consumed; any further leading spaces are
  part of the text, preserving indentation. Missing text creates an empty line.
  Output is `OK WRITE <id> <pos> <new_line_count>`.
- `ERASE <id> <pos>` deletes one line. Output is `OK ERASE <id> <pos> <count>`.
- `REPLACE <id> <from> <to> <needle> <replacement>` performs left-to-right,
  non-overlapping, case-sensitive replacement on the inclusive line range.
  Output is `OK REPLACE <id> <replacements>`.
- `SEARCH <id> <needle>` counts non-overlapping occurrences across all lines and
  reports the first one using one-based line and column numbers. Output is
  `OK SEARCH <id> <count> <line> <column>`; an absent match reports `-1 -1`.
- `STATS <id>` prints `STATS <id> lines=<n> chars=<n> words=<n> longest=<n>
  indent=<n> empty=<n> score=<n>`. Indent counts non-empty lines beginning with
  a space or tab; empty counts lines with no characters.
- `RANK <k>` ranks documents by descending score, then ascending id. The score is
  `5*chars + 20*lines + 7*words + 3*indent + 11*empty`. Output starts with
  `OK RANK <shown>` followed by `<id> <score> <title>` lines.
- `UNDO <n>` rolls back up to `n` recorded mutations, restoring document state.
  Output is `OK UNDO <actually_undone>`. An empty history yields `ERR UNDO`.
- `QUIT` exits successfully.

## Error codes

`ERR CMD`, `ERR ARG`, `ERR ID`, `ERR EXISTS`, `ERR NOENT`, `ERR RANGE`,
`ERR EMPTY`, `ERR RANK`, and `ERR UNDO` are emitted on standard output with exit
code 0. Integer arguments must be decimal digits and at most 2147483647.
