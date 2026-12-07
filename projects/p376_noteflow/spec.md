# NoteFlow CLI specification

NoteFlow is a deterministic stdin/stdout notebook engine. Blank lines are ignored.
`QUIT` or EOF exits with status 0. Every command prints exactly one result block.

## Commands

- `ADD <id> <title> <template> <color> <font> <priority>`
  Creates a note. `id`: `[a-z0-9_]+` (max 24). `title`: printable token (max 32).
  Templates: `plain grid dots`. Colors: `red blue green amber violet`.
  Fonts: `sans serif mono`. Priority: integer 1..100. Duplicate ids are rejected.
  Output: `OK ADD <id>`.
- `EDIT <id> <field> <value>` updates `title template color font priority`.
  Output: `OK EDIT <id> <field>`.
- `REMOVE <id>` deletes the note and all incident links. Output: `OK REMOVE <id>`.
- `LINK <a> <b> <0|1>` connects (`1`) or disconnects (`0`) two distinct notes.
  Output: `OK LINK <a> <b> <mode>`.
- `FLOW <id> <depth>` breadth-first traverses undirected links up to `depth` (0..64).
  It lists notes reachable from the origin, excluding the origin, ordered by
  depth ascending, score descending, then id ascending. Score is
  `priority * 3 + degree * 5` where degree is the note's current link count.
  Output begins `FLOW <count>`, then `NODE <id> <depth> <score> <degree> <priority>`.
- `STATS` reports active note count, undirected link count, floor average priority,
  lower median priority, the highest-degree hub (ties by id), connected components,
  and template/color/font counts. It prints a `STATS` header followed by one line
  per field.
- `UNDO` rolls back the most recent successful mutation and prints `UNDO <action>`.
  History holds at most 32 mutations. With no history: `ERR NO_UNDO`.

## Errors

All errors print `ERR <CODE>` on stdout and never terminate the process.
Codes: `SYNTAX ID TITLE TEMPLATE COLOR FONT PRIORITY FIELD VALUE MODE DEPTH
DUP NO_NOTE SELF_LINK ALREADY_LINKED NOT_LINKED NO_UNDO UNKNOWN`.

## Determinism

All arithmetic is non-negative integer arithmetic. No clock, randomness, network,
or external files are used.
