# Skill Tree Builder

A deterministic stdin/stdout skill-tree editor for a role-playing game.

## Commands
- `INIT <label> <points>` creates a build; points are in `0..1000000000`.
- `NODE ADD <id> <name> <cost> <power> <prereq>` adds a node. IDs are `1..1000000000`,
  costs/powers are `0..1000000`; `prereq=0` means root, otherwise it must exist.
- `NODE UPDATE <id> <cost> <power>` edits an unlearned node.
- `NODE REMOVE <id>` removes an unlearned node that has no dependents.
- `LEARN <id>` spends points when the node is unlearned and its prerequisite is learned.
- `UNDO` reverses the latest successful ADD, UPDATE, REMOVE, or LEARN.
- `QUERY ALL|READY|LEARNED|NAME <text>|TOP <k>|COST <lo> <hi>` lists matching nodes.
- `STATS` prints counts, points, power, average, median and integer score.
- `QUIT` (or EOF) exits. Blank input lines are ignored.

Node listing order is ascending ID except READY (cost then ID) and TOP
(power descending, cost ascending, ID ascending). All arithmetic is integer.
Errors print `ERR <CODE>` and never stop the session.

## Output
`OK ...`, `NODE ...`, `RANK ...`, `EMPTY`, `STATS ...`, or `ERR <CODE>`.
