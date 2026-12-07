# Science Concept Visualizer — CLI Specification

A headless, deterministic catalog engine backing an interactive science
visualizer. Concepts (atomic interactions, ecosystems, chemical reactions,
astronomical events) are stored as scene records with layers, duration
budgets and explanatory text. All arithmetic is integer-only.

## Record model

A scene has: `id` (unique token, alnum/_/-), `domain` (ATOM, ECO, CHEM, ASTRO),
`title` (single-word token), `duration` (integer ms, 100..600000), `layers`
(integer 1..64), `complexity` (integer 0..10000 basis points), `tags`
(comma-separated single-word tokens or `-` for none), and a monotonically
increasing `revision` counter starting at 1 on creation and incrementing
on every successful update.

## Line protocol

Reads lines from stdin, writes one line per accepted command to stdout.
Blank lines and lines starting with `#` are ignored. `EOF` or `QUIT` exits
with code 0. Every invalid command prints `ERR <CODE>` and never crashes.

Commands (uppercase verb, space-separated fields, `|` separates optional
trailing arguments):

```
ADD <id> <domain> <title> <duration> <layers> <complexity> <tags>
UPD <id> <field> <value>
DEL <id>
UNDO <n>
LINK <id> <id> <weight>
QUERY <domain|*> <minDuration> <maxDuration> <tag|->
RANK <domain|*> <k> <primary>
STATS <domain|*>
```

## Command semantics

- `ADD` — creates a scene; error `ERR DUP_ID` if id exists, `ERR BAD_DOMAIN`,
  `ERR BAD_NUM`, `ERR BAD_RANGE`, `ERR BAD_ID`, `ERR BAD_ARGS`.
  Success: `OK ADD <id> <revision>`.
- `UPD` — updates one of `duration`, `layers`, `complexity`, `title`, `tags`,
  `domain`. Success: `OK UPD <id> <revision>`. Unknown field -> `ERR BAD_FIELD`,
  missing id -> `ERR NO_ID`.
- `DEL` — removes a scene, records history. Success: `OK DEL <id>`. Missing ->
  `ERR NO_ID`.
- `UNDO <n>` — rolls back the last `n` state transitions (1..64); undo itself
  is not undoable. Success: `OK UNDO <applied>`. `n` out of range ->
  `ERR BAD_RANGE`; nothing to undo -> `ERR NO_HISTORY`.
- `LINK` — adds a directed weighted edge between two existing scenes (weight
  1..1000), replacing an existing edge weight. Self-links and duplicates with
  same weight -> `ERR BAD_LINK`. Success: `OK LINK <a> <b> <weight>`.
- `QUERY` — filters by domain (or `*`), inclusive duration window, optional tag.
  Success: `OK QUERY <count> <id1> <id2> ...` listing ids in ascending id
  lexicographic order (omit trailing ids when count is 0).
- `RANK` — top-k by `complexity`, `duration`, `layers`, or `degree` (weighted
  in+out link weight). Ties broken by ascending id. Success:
  `OK RANK <k'> <id>:<score> ...` where `k' = min(k, matches)`.
- `STATS` — aggregate report. Success:
  `OK STATS <count> <totalDuration> <avgDuration> <medianDuration> <maxComplexity> <totalLayers> <linkCount>`.
  Integer mean uses floor division; median of even count is floor of the
  average of the two middle values.

## Determinism

No clock, no randomness, no file IO. Output ordering is fully specified by
ascending lexicographic id and fixed integer tie-breaks.
