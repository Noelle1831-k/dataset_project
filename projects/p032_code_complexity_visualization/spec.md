# Code Complexity Visualization

A deterministic stdin/stdout engine for a hierarchy of code components.
Each component stores its id, parent, name, lines of code (loc), cyclomatic
complexity (cc), and duplication in basis points (dup). Invalid commands print
`ERR <CODE>` and never stop the engine. Blank lines are ignored; `EOF` or `QUIT`
terminates with status 0.

## Commands

- `ADD <id> <parent|-> <name> <loc> <cc> <dup>` creates a component.
- `UPDATE <id> <loc> <cc> <dup>` changes its metrics.
- `DELETE <id>` removes a leaf component.
- `UNDO` reverses the most recent ADD, UPDATE, or DELETE.
- `SHOW <id>` prints the item and its direct children sorted by score, then id.
- `TOP <k>` prints the global top-k ranking.
- `STATS` prints aggregates and up to three high-risk recommendations.

Score is `loc + cc*10 + depth*25 + dup/100`, with roots at depth 1. Ranking is
score descending, then id ascending. Statistics use floor division on
non-negative integers. High risk means `cc>=15`, `depth>=4`, or `dup>=3000`.

## Error Codes

`ERR SYNTAX`, `ERR VALUE`, `ERR DUP_ID`, `ERR PARENT`, `ERR NOT_FOUND`,
`ERR CHILDREN`, `ERR UNDO`.
