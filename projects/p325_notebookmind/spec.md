# NotebookMind CLI Contract

NotebookMind is a deterministic stdin/stdout engine for brainstorming notebooks.
Each idea belongs to a numbered page and has a kind, color label, text label,
and an integer weight. Directed links record associations between ideas. All
mutating commands except UNDO are reversible. Blank lines are ignored; `QUIT`
or EOF terminates with status 0.

## Commands

- `CREATE <id> <page> <kind> <color> <label> <weight>`
  Creates an idea. IDs are positive, unique forever (including deleted IDs).
  page is 1..999, weight is 1..100, kind is `idea|map|flow|diagram`, color and
  label are 1..24 non-whitespace token characters.
- `UPDATE <id> <field> <value>`
  Updates one of `page|kind|color|label|weight`; the value must satisfy the
  same domain rules as CREATE.
- `DELETE <id>`
  Removes an active idea. Incident links are retained but ignored while an
  endpoint is inactive, so UNDO restores the complete local graph.
- `LINK <a> <b> <strength>`
  Adds or retargets a directed edge a -> b. strength is 1..9; self links are
  rejected. Links between any pages are allowed.
- `UNDO`
  Reverses the most recent successful mutation. At most 200 recent actions
  are retained.
- `RANK <page> <k> <kind|*>`
  Ranks active ideas on a page. Score is `weight * 10 + inbound_strength * 3`.
  Order: score descending, then id ascending. Emits up to k entries.
- `FIND <page> <text>`
  Case-sensitive substring search over label, color, and kind. Matches are
  listed by ascending id.
- `STATS <page|*>`
  Emits count, weight sum, floor mean, lower median, min, max, distinct color
  count, and counts for idea/map/flow/diagram. Empty groups use zeroes.

## Output

Success lines begin with `OK` except query result records. RANK begins with
`RANK <n>` followed by `ITEM <id> <score>`. FIND begins with `FIND <n>`
followed by `ITEM <id> <label>`. STATS is one fixed positional line. Errors
are `ERR <CODE>` and never abort the process.
