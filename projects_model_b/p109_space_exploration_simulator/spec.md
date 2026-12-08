# Space Exploration Simulator

A deterministic stdin/stdout colony-management engine. Blank lines are ignored;
`EXIT`, `QUIT`, or EOF end the session with status 0. Invalid input always prints
one `ERR <CODE>` line and keeps the session alive.

## Entities
A planet has a lowercase identifier, a kind (`rocky`, `gas`, `ice`), and six
integer statistics. Registration supplies resource (0..100), danger (0..100), and
civilization (0..100). Fleet starts at 6/8/4 by kind and technology starts at 1.
Score = 100 + 3*resource + 2*civ - 2*danger + 4*fleet + 6*tech.

Status precedence: `HAZARD` when danger >= 70; otherwise `THRIVING` when
resource >= 60 and civ >= 50; otherwise `FRAGILE` when resource < 20 or civ < 20;
otherwise `STABLE`.

## Commands
- `REGISTER <id> <kind> <resource> <danger> <civ>` creates a colony.
- `UPGRADE <id> <field> <amount>` adjusts `resource`, `danger`, `civ`, `fleet`,
  or `tech`; amount is 1..20 and the resulting value must stay in range.
- `REMOVE <id>` deletes a colony.
- `ROLLBACK <steps>` restores an earlier post-mutation snapshot.
- `FILTER <field> <lt|le|gt|ge|eq> <value>` lists ids in lexical order.
- `LEADERBOARD <field> <k>` ranks metric descending, id ascending, 1..20 rows.
- `REPORT` emits REPORT, STATUS, and OUTLIER lines using floor arithmetic.

## Errors
`ERR COMMAND`, `ERR ARG`, `ERR SYNTAX`, `ERR RANGE`, `ERR EXISTS`,
`ERR NOT_FOUND`, `ERR CAPACITY`, and `ERR HISTORY` are diagnostic only.
